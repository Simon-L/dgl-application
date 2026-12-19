
#include <cstdint>
#include <cstdlib>

#include "Application.hpp"
#include "Base.hpp"
#include "Color.hpp"
#include "Image.hpp"
#include "Geometry.hpp"
#include "StandaloneWindow.hpp"
#include "dpf/distrho/DistrhoUtils.hpp"

#include "svg_knob.h"

struct MyStandaloneWindow : public StandaloneWindow, public IdleCallback
{
  DGL::Image img;

  void idleCallback() override {
    repaint();
  }
  
  float rot = 0;
  float begin_rot = 0;
  float begin_rot_y = 0;
  MyStandaloneWindow(Application& app) : StandaloneWindow(app) {
    img = DGL::Image(buffer, 640, 480, kImageFormatBGRA);
    addIdleCallback(this);
    inittvg();
    if (items_map["gain"]) {
      rot = -150;
      rotatePaint(items_map["gain"], rot);
    }
    uds();
    done();
  }
  
  int n = 1;
  void onDisplay() override {
    const GraphicsContext& ctx(getGraphicsContext());
    img.loadFromMemory(buffer, 640, 480, kImageFormatBGRA);
    img.drawAt(ctx, Point<int>(0,0));
  }

  bool drag_knob1 = false;
  bool onMouse(const MouseEvent& ev) override {
    if ((ev.press == true) && !drag_knob1) {
      d_stdout("%f %f", ev.pos.getX(), ev.pos.getY());
      for (auto it = items.rbegin(); it != items.rend(); ++it) {
        if (it->first->intersects(ev.pos.getX(), ev.pos.getY(), 1, 1, false)) {
          if (std::strcmp(it->second.c_str(), "gain_hit") == 0) {
            drag_knob1 = true;
            begin_rot_y = ev.pos.getY();
            begin_rot = rot;
            d_stdout("begin drag knob1, starting at -> %f", begin_rot);
            break;
          }
        }
      }
    }
    if ((ev.press == false) && (drag_knob1)) {
      drag_knob1 = false;
      begin_rot = rot;
      d_stdout("end drag knob1, setting to -> %f", begin_rot);
    }
    return true;
  }

  bool onMotion(const MotionEvent& ev) override {
    if (drag_knob1) {
      if (items_map["gain"]) {
        auto d = ((ev.pos.getY() - begin_rot_y) * -1.0)/256.0;
        rot = std::clamp(begin_rot + (d * 300), -150.0, +150.0);
        rotatePaint(items_map["gain"], rot);
        uds();
      }
    }
    return true;
  }

};

int main(int argc, char const *argv[])
{
  Application app;
  MyStandaloneWindow win(app);
  win.setSize(640, 480);
  win.show();
  d_stdout("Hello, world");
  app.exec();
  std::exit(0);
}