# Service provider search normalization

How many of the first five search results actually offer the service a customer requested? Our team studied washing machine repair searches in Saint Petersburg across Yandex Services, Profi.ru and Avito Services. Each marketplace presents profiles, listings and promoted results differently.

I built the normalization component that converts saved pages and search logs into comparable records. The project processed **5,535 card records across 1,128 search attempts**, including repeat appearances. The figures describe the original study. This repository includes synthetic examples for reproducing the processing steps offline.

## What I implemented

- A C++17 command-line program that validates JSON, joins cards to the search plan and extracts platform-specific fields from HTML using json-c and libxml2.
- A ranking algorithm that distinguishes a planned slot, an observed position and a verified organic rank. It retains ads and repeated appearances for auditing.
- Python adapters for workbook export, document download, checksum verification, concurrent batch processing and versioned publication. Each upload is checked by reading it back.
- Acceptance tests covering ambiguous profiles, missing documents, repeated impressions, promotion labels and interrupted report writes.

The team used the output for relevance assessment and comparisons across dates. The search collector, database server, model and dashboard are separate components.

## Two decisions that affect the results

**Keep service conditions attached to the right service.** A provider may offer drain pump replacement and advertise home visits for electrical work. Looking for both phrases anywhere on the page would give a misleading match. The Yandex extractor preserves the service hierarchy and leaves the pump's home-visit flag unknown unless that node supplies a value.

**Preserve uncertainty in ranking.** If the fourth result has an unknown advertising status, the fifth result can be known to be organic while its exact organic rank remains unknown. The normalizer retains the impression and stops assigning ranks that depend on the missing evidence.

## Run the offline example

Use macOS or Linux with a UTF-8 locale, CMake 3.16+, a C++17 compiler, Python 3.10+, json-c and libxml2 development files. The file publication code uses POSIX locks and symbolic links. The demo and tests need no credentials or third-party Python packages.

On macOS with Homebrew and the Apple command line tools installed, run `brew install cmake json-c libxml2`. On Debian or Ubuntu, install `build-essential cmake libjson-c-dev libxml2-dev python3`.

From the repository root, run these commands once in a fresh checkout.

```sh
cmake -S . -B build -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build build
python3 test_acceptance.py build/normalize_cards -v
python3 examples/make_demo.py
./build/normalize_cards demo/archive demo/metadata demo/result demo/journal.jsonl --optional-png
python3 -m json.tool demo/result/search_results.jsonl
```

The generator creates a new `demo/` directory and refuses to overwrite an existing one. Reuse its inputs for subsequent runs. The five synthetic impressions contain one ad and one uncertain result. Positions 1 and 3 become organic ranks 1 and 2. Three slots remain unknown and `top5_state` is `partial`.

## Data contract

The CLI reads `ARCHIVE/cards/<row_id>.json` with `row_id`, `url`, `collected_at` and `extracted_text`. Matching HTML and PNG files share the same stem. The example uses `--optional-png` because its pages have no screenshots.

The two metadata tables link a card to its scenario through `row_id` and `scenario_id`. The optional search journal records the actual sequence of impressions. Without a journal the program still normalizes cards and leaves the search report empty.

| Output | One line represents | Typical use |
| --- | --- | --- |
| `cards.jsonl` | One accepted card with its query, profile fields and impression links | Relevance review and provider matching |
| `search_results.jsonl` | One search attempt, including ads and five organic slots | Ranking and coverage analysis |
| `missing_first_slice.jsonl` | One planned first-round card missing from the accepted set | Distinguishing missing files from rejected input |

Exit code 0 means the run completed without counted errors. Code 1 means reports were produced with data errors. Code 2 indicates invalid arguments or a fatal processing error. Inspect stderr for extraction warnings even on a successful run.

## Code map

| Location | Responsibility |
| --- | --- |
| [bin/src](bin/src) and [bin/include](bin/include) | C++ processing, HTML extraction, ranking and report publication |
| [export_metadata.py](export_metadata.py) | Optional conversion of the original Russian workbook schema to CSV using openpyxl |
| [avito_badges.py](avito_badges.py) | Match promotion labels to individual listing IDs in saved search HTML |
| [capture_api.py](capture_api.py) and [local_capture.py](local_capture.py) | Separate network operations from offline preparation and validation |
| [normalize_all.py](normalize_all.py) | Batch scheduling, retry policy and resumable processing |
| [provider_id.ts](provider_id.ts) | Optional TypeScript helper for comparing provider identities within a marketplace |

For the adapter contract, additional tests and deployment settings, see [API integration](API_PUBLICATION.md).
