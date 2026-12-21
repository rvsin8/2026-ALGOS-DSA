#include <algorithm>
#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <stdexcept>
#include <string>
#include <vector>

namespace fs = std::filesystem;
struct Frame {
    int left, right, mid;
    enum Event { TooSmall, TooLarge, Match, Empty } event;
};
struct Case {
    std::string key, title;
    std::vector<int> data;
    int target;
};

std::vector<Frame> trace(const Case& c) {
    if (!std::is_sorted(c.data.begin(),c.data.end())) throw std::invalid_argument("Trace requires sorted data");
    std::vector<Frame> out;
    int left=0, right=static_cast<int>(c.data.size())-1;
    for (;;) {
        if (left>right) {out.push_back({left,right,-1,Frame::Empty});break;}
        const int mid=left+(right-left)/2;
        if (c.data[mid]==c.target) {out.push_back({left,right,mid,Frame::Match});break;}
        if (c.data[mid]<c.target) {out.push_back({left,right,mid,Frame::TooSmall});left=mid+1;}
        else {out.push_back({left,right,mid,Frame::TooLarge});right=mid-1;}
    }
    return out;
}

std::string name(const Case& c, size_t i) {
    return c.key=="find" && i==0?"index.html":c.key+"-"+std::to_string(i+1)+".html";
}

std::string decision(const Case& c, const Frame& f) {
    if(f.event==Frame::Empty) return "The interval is empty. Return −1.";
    if(f.event==Frame::Match) return "Found "+std::to_string(c.target)+" at index "+std::to_string(f.mid)+".";
    const auto v=std::to_string(c.data[f.mid]);
    if(f.event==Frame::TooSmall) return v+" is too small. Move the left boundary to "+std::to_string(f.mid+1)+".";
    return v+" is too large. Move the right boundary to "+std::to_string(f.mid-1)+".";
}
std::string source_line(const Frame& f){
    switch(f.event){
     case Frame::Empty:return "L10";
     case Frame::Match:return "L6";
     case Frame::TooSmall:return "L7";
     case Frame::TooLarge:return "L8";
    }
    throw std::logic_error("unreachable trace event");
}

std::string render(const Case& current, const std::vector<Case>& examples, const std::vector<Frame>& frames, size_t step){
    std::string h="<nav class=\"examples\" aria-label=\"Example inputs\">";
    for(const Case& e:examples){
        h+="<a href=\""+name(e,0)+"\"";
        if(e.key==current.key) h+=" aria-current=\"page\"";
        h+=">"+e.title+"</a>";
    }
    const Frame& f=frames.at(step);
    h+="</nav><section id=\"trace\" tabindex=\"-1\" aria-labelledby=\"step-title\"><header><h2 id=\"step-title\">Look for "+std::to_string(current.target)+"</h2>";
    h+="<p class=\"cursor\">Step "+std::to_string(step+1)+" / "+std::to_string(frames.size())+"</p></header>";
    h+="<p>Inclusive bounds: <strong>left = "+std::to_string(f.left)+", right = "+std::to_string(f.right)+"</strong>.</p>";
    if(f.mid>=0) h+="<p>Inspect midpoint <strong>index "+std::to_string(f.mid)+"</strong>.</p>";
    if(current.data.empty()) h+="<p class=\"empty\">No input values</p>";
    else {
        h+="<ol class=\"tape\" aria-label=\"Array positions\" start=\"0\">";
        for(size_t i=0;i<current.data.size();++i){
            const int k=static_cast<int>(i);
            const bool live=k>=f.left && k<=f.right;
            const bool probe=k==f.mid;
            h+="<li class=\""+std::string(probe?"mid":live?"live":"out")+"\"><span>["+std::to_string(i)+"]</span><b>"+std::to_string(current.data[i])+"</b>";
            h+="<small>"+std::string(probe?(f.event==Frame::Match?"Found":"Midpoint"):live?"Candidate":"Outside")+"</small></li>";
        }
        h+="</ol>";
    }
    h+="<figure><figcaption>What happens next</figcaption><p id=\"decision\">"+decision(current,f)+"</p>";
    h+="<a href=\"https://github.com/rvsin8/2026-ALGOS-DSA/blob/a901f20e497a6edb831711a10307c985074ae32c/JAVA/BINARY%20SEARCH/binary_search.java#"+source_line(f)+"\">Inspect Java "+source_line(f)+"</a></figure>";
    h+="<nav class=\"stepper\" aria-label=\"Trace steps\">";
    if(step)h+="<a href=\""+name(current,step-1)+"\">← Previous step</a>";
    else h+="<span>First step</span>";
    if(step+1<frames.size())h+="<a href=\""+name(current,step+1)+"\">Next step →</a>";
    else h+="<a href=\""+name(current,0)+"\">↺ Replay trace</a>";
    h+="</nav></section><details><summary>Why can we cross out those positions?</summary>";
    h+="<p>The input is sorted. If the midpoint is too small, everything to its left is also too small. If it is too large, every value to its right is also too large. After each miss, the inclusive interval becomes strictly smaller. The lab shows the pre-decision interval on every step.</p></details>";
    return h;
}

void self_test() {
    int checked=0;
    for(unsigned mask=0;mask<512;++mask) for(int target=-5;target<=5;++target){
        Case c{"","",{},target};
        for(int index=0;index<9;++index)if(mask & (1u<<index))c.data.push_back(index-4);
        const auto good=std::find(c.data.begin(),c.data.end(),target);
        const bool present=good!=c.data.end();
        const auto position=static_cast<int>(good-c.data.begin());
        const auto steps=trace(c);
        for(size_t i=0;i<steps.size();++i){
            const auto x=steps[i];
            if(present)assert(x.left<=position && position<=x.right);
            if(i){
                const auto y=steps[i-1];
                assert(x.left>=y.left && x.right<=y.right);
                assert(x.right-x.left<y.right-y.left);
            }
        }
        assert(present ? (steps.back().event==Frame::Match&&steps.back().mid==position) : steps.back().event==Frame::Empty);
        ++checked;
    }
    bool rejected=false;
    try {trace({"","",{2,1},1});}catch(const std::invalid_argument&){rejected=true;}
    assert(rejected);
    std::cout<<checked<<" search traces match linear search; shrinking windows and unsorted rejection verified.\n";
}

int main(int argc,char** argv){
    if(argc==2 && std::string(argv[1])=="--self-test"){self_test();return 0;}
    if(argc!=3){std::cerr<<"usage: trace template.html output-directory\n";return 2;}
    try{
        const std::vector<int> shared{-6,-2,1,4,9,11,18,24,31};
        const std::vector<Case> examples{
            {"find","Find an interior value",shared,18},
            {"gap","Miss between values",shared,12},
            {"edge","Find the first value",shared,-6},
            {"one","One value, no match",{4},1},
            {"empty","Empty input",{},4}
        };
        std::ifstream in(argv[1]);
        const std::string tmpl{std::istreambuf_iterator<char>(in),{}};
        const auto marker=tmpl.find("<!-- TRACE -->");
        if(marker==std::string::npos) throw std::runtime_error("missing template marker");
        fs::create_directories(argv[2]);
        for(const auto& c:examples){
            const auto steps=trace(c);
            for(size_t i=0;i<steps.size();++i){
                std::ofstream page(fs::path(argv[2])/name(c,i));
                page << tmpl.substr(0,marker)<<render(c, examples, steps,i)<<tmpl.substr(marker+14);
                if(!page)throw std::runtime_error("could not write a page");
            }
        }
    }catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
}
