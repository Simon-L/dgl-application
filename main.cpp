
#include <cstdint>
#include <cstdlib>

#include "Application.hpp"
#include "Base.hpp"
#include "Color.hpp"
#include "Geometry.hpp"
#include "StandaloneWindow.hpp"
#include "dpf/distrho/DistrhoUtils.hpp"

struct MyApplication : public Application {

  MyApplication() : Application(true) {
  }

  ~MyApplication() {
  }

};

struct MyStandaloneWindow : public StandaloneWindow, public IdleCallback
{
  void idleCallback() override {
    repaint();
  }
  
  MyStandaloneWindow(Application& app) : StandaloneWindow(app) {
    addIdleCallback(this);
    done();
  }

  int n = 1;
  void onDisplay() override {
    const GraphicsContext& ctx(getGraphicsContext());
    n++;
    for (int i = 0; i < (n % 512); i++) {
      float x = std::rand()/(float)RAND_MAX * (float)getWidth();
      float y = (std::rand()/(float)RAND_MAX * (float)getHeight());
      uint8_t cr = (uint8_t)(std::rand()/(float)RAND_MAX * 255);
      uint8_t cg = (uint8_t)(std::rand()/(float)RAND_MAX * 255);
      uint8_t cb = (uint8_t)(std::rand()/(float)RAND_MAX * 255);
      Rectangle<int> r(x, y, 50, 50);
      Color(cr, cg, cb).setFor(ctx);
      r.draw(ctx);
    }
    d_stdout("%d", n);
  }
};

int main(int argc, char const *argv[])
{
  MyApplication app;
  MyStandaloneWindow win(app);
  win.setSize(640, 480);
  win.show();
  d_stdout("Hello, world");
  app.exec();
  std::exit(0);
}