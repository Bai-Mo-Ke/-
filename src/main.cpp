#include "core/game_manager.h"
#include "scenes/demo_scene.h"
#include "utils/log.h"

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;

    // 日志等级：0=静音  1=重要  2=全部
    Log::getInstance().setLevel(3);

    auto& gm = GameManager::getInstance();
    gm.init("RPG Demo", 1024, 768);
    gm.changeScene(std::make_unique<DemoScene>());
    gm.run();

    return 0;
}
