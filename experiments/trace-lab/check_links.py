"""Verify browser-facing links and indicated decisions in the generated pages."""
from html.parser import HTMLParser
from pathlib import Path
import sys

class Scan(HTMLParser):
    def __init__(self, document):
        super().__init__()
        self.links = []
        self.forward = None
        self.pending = None
        self.feed(document)
    def handle_starttag(self, tag, pairs):
        if tag == "a":
            self.pending = dict(pairs).get("href")
            if self.pending and self.pending.endswith(".html"):
                self.links.append(self.pending)
    def handle_data(self,text):
        if self.pending is not None and text == "Next step →":
            self.forward = self.pending
    def handle_endtag(self,tag):
        if tag=="a":
            self.pending=None

def check(site):
    expected={"index.html":"Found 18 at index 6.", "gap-1.html":"Return −1.",
              "edge-1.html":"Found -6 at index 0.", "one-1.html":"Return −1.", "empty-1.html":"Return −1."}
    all_seen=set()
    for start,outcome in expected.items():
        seen=set()
        page=start
        while True:
            assert page not in seen, page
            seen.add(page)
            doc=(site/page).read_text()
            parsed=Scan(doc)
            assert all((site/link).is_file() for link in parsed.links),page
            assert 'id="decision"' in doc and 'aria-label="Trace steps"' in doc,page
            if parsed.forward is None:
                assert outcome in doc,(page,outcome)
                break
            page=parsed.forward
        all_seen.update(seen)
    assert all_seen=={p.name for p in site.glob("*.html")}
    print(f"{len(all_seen)} linked pages and all five terminal states verified.")
if __name__=="__main__":
    check(Path(sys.argv[1]))
