#include <map>
#include <memory>
#include "thorvg-1/thorvg.h"

static constexpr int WIDTH = 640;
static constexpr int HEIGHT = 480;
static char buffer[WIDTH * HEIGHT * sizeof(uint32_t)];

struct Ctx { tvg::Accessor* acc; std::vector<std::pair<tvg::Paint*, std::string>>* items; };
std::vector<std::pair<tvg::Paint*, std::string>> items;
std::map<std::string, tvg::Paint*> items_map;
std::unique_ptr<tvg::Accessor> acc;
tvg::SwCanvas* canvas;
tvg::Picture* picture;

void inittvg() {
  tvg::Initializer::init(2);
  canvas = tvg::SwCanvas::gen();
  canvas->target((uint32_t*)buffer, WIDTH, WIDTH, HEIGHT, tvg::ColorSpace::ARGB8888);
  picture = tvg::Picture::gen();
  picture->accessible = true;
  auto acc = std::unique_ptr<tvg::Accessor>(tvg::Accessor::gen());
  tvg::Result r;
  r = picture->load("../res/panel.svg");
  r = canvas->add(picture);
  Ctx ctx{acc.get(), &items};
  acc->set(picture, [](const tvg::Paint* p, void* d) -> bool {
      auto* c = static_cast<Ctx*>(d);
      if (auto* name = c->acc->name(p->id)) {  // original SVG id, if any
          c->items->push_back({const_cast<tvg::Paint*>(p), name});
      }
      return true;
  }, &ctx);

  for (auto& i : items) {
    d_stdout("%u %s, ", i.first->id, i.second.c_str());
    items_map[i.second] = i.first;
  }
}

void uds() {
  auto m = picture->transform();
  picture->transform(m);
  canvas->update();
  canvas->draw();
  canvas->sync();
}

tvg::Point centerOf(tvg::Paint* p) {
  tvg::Point pt4[4];
  p->bounds(pt4);
  return tvg::Point(pt4[0].x + (pt4[2].x - pt4[0].x)/2,
                    pt4[0].y + (pt4[2].y - pt4[0].y)/2);
}

tvg::Result rotatePaint(tvg::Paint* p, float degree) {
    auto c = centerOf(p);
    auto ret = p->translate(-c.x, -c.y);
    ret = p->rotate(degree);
    c = centerOf(p);
    ret = p->translate(-c.x, -c.y );
    return ret;
}