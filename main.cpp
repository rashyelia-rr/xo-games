#include "G7_Game.h"

using namespace std;

int main() {
    auto ui = make_shared<g7_ui>();
    auto b = make_shared<g7_board>();
    auto ps = ui->setup_players();

    bgf::GameEngine<char> eng(b, ps, ui);
    eng.run();

    return 0;
}
