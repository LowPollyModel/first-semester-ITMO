"""Generate a small, entirely synthetic input archive. No network access."""
import csv
import json
from pathlib import Path


def main():
    root = Path("demo")
    root.mkdir(exist_ok=False)
    cards = root / "archive" / "cards"
    cards.mkdir(parents=True)
    metadata = root / "metadata"
    metadata.mkdir()
    platform = "Яндекс Исполнители"
    service = "Замена сливного насоса стиральной машины"
    query = service + " на дому"
    shows = []
    with (metadata / "scenarios.csv").open("w", encoding="utf-8", newline="") as stream:
        writer = csv.writer(stream)
        writer.writerow(["scenario_id", "planned_query", "query_type", "target", "condition"])
        writer.writerow(["S019", query, "С ограничением", service, "Выезд на дом"])
    with (metadata / "markup.csv").open("w", encoding="utf-8", newline="") as stream:
        writer = csv.writer(stream)
        writer.writerow(["row_id", "scenario_id", "slice", "platform", "planned_position"])
        for pos, ad in enumerate([False, True, False, None, False], 1):
            row = f"S019-1-1-{pos}"
            writer.writerow([row, "S019", "Первый", platform, pos])
            slug = f"DemoProvider-{pos}"
            url = f"https://uslugi.yandex.ru/profile/{slug}"
            record = dict(row_id=row, url=url, collected_at="2026-01-01T10:00:00Z", extracted_text=service)
            (cards / f"{row}.json").write_text(json.dumps(record, ensure_ascii=False), encoding="utf-8")
            business = {"@type": "LocalBusiness", "name": f"Demo {pos}", "description": service}
            washing = {"name": "Ремонт и установка стиральных машин", "services": [{"name": service}]}
            other = {"name": "Электромонтаж", "attrs": {"isAbleToDeparture": True}, "services": []}
            worker = dict(seoid=str(pos), seoname=slug, occupations=[
                {"name": "Ремонт", "specializations": [washing, other]}])
            state = {"workers": {"items": {"demo": worker}}}
            html = (f'<link rel="canonical" href="{url}">'
                    f'<script type="application/ld+json">{json.dumps(business)}</script>'
                    f'<script id="__PRELOADED_STATE__">{json.dumps(state)}</script>')
            (cards / f"{row}.html").write_text(html, encoding="utf-8")
            shows.append(dict(row_id=row, position_in_results=pos, is_ad=ad))
    journal = dict(collection_id="demo", status="ok", scenario_id="S019",
                   platform=platform, slice="Первый", impressions=shows)
    (root / "journal.jsonl").write_text(json.dumps(journal) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
