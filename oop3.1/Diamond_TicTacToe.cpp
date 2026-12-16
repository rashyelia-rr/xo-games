#include "Diamond_TicTacToe.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <cstdlib>
#include <utility>
#include <random> 
#include <vector>

XOdiamondBoard::XOdiamondBoard()
    :bgf::Board<char>(7, 7, BLANK) {
    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 7; j++) {
            if (abs(i - 3) + abs(j - 3) > 3) {
                board[i][j] = INVALID;
            }
        }
    }
}

bool XOdiamondBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool XOdiamondBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK ||
        board[x][y] == INVALID) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

std::unique_ptr<bgf::Board<char>> XOdiamondBoard::clone() const {
    return std::make_unique<XOdiamondBoard>(*this);
}

bool XOdiamondBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    int dx[] = { 0, 1, 1, 1 };
    int dy[] = { 1, 0, 1, -1 };

    bool has_three[4] = { false, false, false, false };
    bool has_four[4] = { false, false, false, false };

    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 7; j++) {

            if (board[i][j] != s)
                continue;

            for (int d = 0; d < 4; d++) {
                bool three = true;
                for (int k = 0; k < 3; k++) {
                    int x = i + k * dx[d];
                    int y = j + k * dy[d];

                    if (!in_bounds(x, y) || board[x][y] != s) {
                        three = false;
                        break;
                    }
                }

                if (three)
                    has_three[d] = true;
                bool four = true;

                for (int k = 0; k < 4; k++) {
                    int x = i + k * dx[d];
                    int y = j + k * dy[d];

                    if (!in_bounds(x, y) || board[x][y] != s) {
                        four = false;
                        break;
                    }
                }

                if (four)
                    has_four[d] = true;
            }
        }
    }
      for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {

            if (i != j && has_three[i] && has_four[j])
                return true;
        }
    }
    return false;
}


bool XOdiamondBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 25 && !is_win(player);
}

std::vector<bgf::Move<char>> XOdiamondBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(25 - n_moves);


    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// ==================== XOMinimaxPlayer ====================

XODiamondMinimaxPlayer::XODiamondMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

char XODiamondMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int XODiamondMinimaxPlayer::evaluate(const bgf::Board<char>& b) const {
    const auto& m = b.get_board_matrix();
    char me = this->symbol, opp = opponent_symbol();
    int dx[] = { 0, 1, 1, 1 };
    int dy[] = { 1, 0, 1, -1 };
    int score = 0;

    for (int i = 0; i < b.get_rows(); ++i)
        for (int j = 0; j < b.get_columns(); ++j)
            for (int d = 0; d < 4; ++d) {
                int mine = 0, theirs = 0;
                bool ok = true;
                for (int k = 0; k < 4; ++k) {
                    int x = i + k * dx[d], y = j + k * dy[d];
                    if (!b.in_bounds(x, y) || m[x][y] == '#') { ok = false; break; }
                    if (m[x][y] == me) ++mine;
                    else if (m[x][y] == opp) ++theirs;
                }
                if (!ok) continue;
                if (theirs == 0) score += mine * mine;
                else if (mine == 0) score -= theirs * theirs;
            }
    return score;
}

int XODiamondMinimaxPlayer::minimax(
    bgf::Board<char>& sim_board,
    int depth,
    int alpha,
    int beta,
    bool is_maximizing) const {

    bgf::Player<char> self_probe(
        "AI", this->symbol, bgf::PlayerType::AI);

    bgf::Player<char> opp_probe(
        "Opponent", opponent_symbol(), bgf::PlayerType::AI);

    // Terminal states (faster win = higher score, faster loss = lower score)
    if (sim_board.is_win(self_probe))
        return 10000 + depth;

    if (sim_board.is_win(opp_probe))
        return -10000 - depth;

    if (sim_board.is_draw(self_probe))
        return 0;

    // Depth limit reached: estimate the position with the heuristic
    if (depth == 0)
        return evaluate(sim_board);

    char current_symbol = is_maximizing
        ? this->symbol
        : opponent_symbol();

    auto moves = sim_board.get_valid_moves(current_symbol);

    if (moves.empty())
        return 0;

    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();

        for (const auto& move : moves) {
            if (!sim_board.update_board(move))
                continue;

            int score = minimax(sim_board, depth - 1, alpha, beta, false);

            sim_board.undo_move(move);

            best_score = std::max(best_score, score);
            alpha = std::max(alpha, best_score);

            if (beta <= alpha)
                break;   // alpha-beta cut
        }

        return best_score;
    }
    else {
        int best_score = std::numeric_limits<int>::max();

        for (const auto& move : moves) {
            if (!sim_board.update_board(move))
                continue;

            int score = minimax(sim_board, depth - 1, alpha, beta, true);

            sim_board.undo_move(move);

            best_score = std::min(best_score, score);
            beta = std::min(beta, best_score);

            if (beta <= alpha)
                break;   // alpha-beta cut
        }

        return best_score;
    }
}
std::optional<bgf::Move<char>> XODiamondMinimaxPlayer::choose_move() {

    const bgf::Board<char>* original_board = this->get_board_ptr();

    if (!original_board)
        return std::nullopt;

    // Work on a private copy so the real board is never touched
    std::unique_ptr<bgf::Board<char>> sim_board = original_board->clone();

    if (!sim_board)
        return std::nullopt;

    auto moves = sim_board->get_valid_moves(this->symbol);

    if (moves.empty())
        return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::vector<bgf::Move<char>> best_moves;

    for (const auto& move : moves) {

        if (!sim_board->update_board(move))
            continue;

        // After my move it is the opponent's turn -> minimizing
        int score = minimax(*sim_board, 3, -1000000, 1000000, false);

        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_moves.clear();
        }
        if (score == best_score)
            best_moves.push_back(move);
    }

    if (best_moves.empty())
        return std::nullopt;

    // Random tie-break so the AI doesn't always pick the first free cell
    static std::mt19937 rng{ std::random_device{}() };
    std::uniform_int_distribution<int> dist(0, static_cast<int>(best_moves.size()) - 1);
    return best_moves[dist(rng)];
}

// ==================== XOdiamondConsoleUI ====================

XOdiamondConsoleUI::XOdiamondConsoleUI()
    : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> XOdiamondConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<XODiamondMinimaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };


    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}


std::optional<bgf::Move<char>> XOdiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 6): ";


    while (!(std::cin >> x >> y) || x < 0 || x > 6 || y < 0 || y > 6 ||
        abs(x - 3) + abs(y - 3) > 3) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Choose a cell inside the diamond (0 to 6): ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
