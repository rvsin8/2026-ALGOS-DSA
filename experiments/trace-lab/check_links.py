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
    expected["repeat-1.html"]="Found 4 at index 2."
    import re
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
            if 'id="predict-title"' in doc:
                assert 'id="decision"' not in doc and '>Found</small>' not in doc
                routes=[link for link in parsed.links if re.search(r'-(left|right|match|reveal)\.html$',link)]
                assert len(set(routes))==4 and parsed.forward is None
                decisions=set()
                nexts=set()
                correct=0
                for route in routes:
                    assert route not in seen
                    seen.add(route)
                    reply=(site/route).read_text()
                    rh=Scan(reply)
                    assert all((site/link).is_file() for link in rh.links)
                    assert page in rh.links
                    match=re.search(r'id="decision">([^<]+)',reply)
                    assert match and 'id="predict-title"' not in reply
                    decisions.add(match[1])
                    nexts.add(rh.forward)
                    selected='id="prediction-feedback"' in reply
                    assert selected == (not route.endswith("-reveal.html"))
                    if selected:
                        direction = "match" if match[1].startswith("Found") else (
                            "right" if "too small" in match[1] else "left")
                        is_correct=route.endswith(f"-{direction}.html")
                        assert ("Correct." in reply)==is_correct
                        correct+=is_correct
                assert len(decisions)==len(nexts)==correct==1
                doc=(site/routes[-1]).read_text()
                parsed=Scan(doc)
            assert 'id="decision"' in doc and 'aria-label="Trace steps"' in doc,page
            if parsed.forward is None:
                assert outcome in doc,(page,outcome)
                break
            page=parsed.forward
        all_seen.update(seen)
    assert all_seen=={p.name for p in site.glob("*.html")}
    print(f"{len(all_seen)} linked pages and all six terminal states verified.")
if __name__=="__main__":
    check(Path(sys.argv[1]))
