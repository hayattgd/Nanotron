#include "application.h"

using namespace Nanotron;

int main() {
  Application *app = new Application();
  while (app->IsRunning()) {
    app->Update();
  }
  app->Exit();
  delete app;
  return 0;
}
