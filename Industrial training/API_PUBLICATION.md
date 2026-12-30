# Optional API integration

The offline workflow in the [README](README.md) is self-contained. The HTTP client expects a compatible capture service. This repository does not ship a server, credentials, production URLs or original captures.

## Test the adapter offline

After running the demo, use a fresh working directory for the adapter check.

```sh
python3 test_read_s019.py build/normalize_cards demo/archive demo/metadata demo/result/cards.jsonl demo/check
```

The test substitutes HTTP responses, compares five service catalogs with the local run and simulates missing documents and ambiguous Avito promotion labels. Diagnostics for intentionally missing documents are expected. Check the final exit code.

## Input and output

1. The client lists attempts via `GET /v1/captures` with pagination, then fetches an individual attempt using `GET /v1/captures/{run_id}`.
2. It retrieves card metadata and documents via `GET /v1/cards/{row_id}` and `GET /v1/documents/{id}`. It checks snapshot identity and verifies SHA-256 when provided.
3. The local adapter prepares an archive, metadata and journal. It runs the C++ program with `--api-capture`, checks that all required cards survived and reconciles the five source slots with the promotion evidence.
4. The client sends a JSON bundle with `schema_version`, `run_id` and `reports` to `PUT /v1/captures/{run_id}/normalizations/{version}`. The version is the SHA-256 digest of the canonical JSON bytes. A GET at the same path verifies the stored content.

## Configuration

Set `SEARCH_API_BASE` explicitly to a trusted HTTPS endpoint. Supply tokens through your process environment or a secret manager. Never commit credentials or runtime directories.

- `read_s019.py BINARY METADATA NEW_DIRECTORY` uses `API_TOKEN` to process the original S019 pilot scenario. Adding `--publish` enables writes and requires `PUBLISHER_TOKEN`.
- `normalize_all.py BINARY METADATA OUTPUT` uses `PUBLISHER_TOKEN` and **publishes** results, including with `--sample`. The default worker count is six. A repeated run skips confirmed IDs listed in `manifest.jsonl`. Use a fresh directory after changing the normalization rules.

For workbook import, install `requirements.txt` in a virtual environment and use `python3 export_metadata.py INPUT.xlsx METADATA`. The workbook must have the Russian sheet names and columns defined in the exporter. The demo generates equivalent CSV files directly.

Keep working directories outside the repository. Reports can include names, account identifiers, URLs and full page text. Review any data separately before sharing it.
