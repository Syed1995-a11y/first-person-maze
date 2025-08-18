// First-Person Maze (text version) — single-file C++
// - Generates a random perfect maze using DFS backtracking
// - Move with W/A/S/D (then press Enter)
// - Start = S, Exit = E, You = P, Walls = #
//
// Build: g++ src/main.cpp -o maze
// Run:   ./maze

#include <bits/stdc++.h>
using namespace std;

struct Cell {
    int r, c;
};

static const int DR[4] = {-2, 0, 2, 0}; // N,E,S,W (step by 2 to carve walls between)
static const int DC[4] = {0, 2, 0, -2};

static bool inBounds(int r, int c, int H, int W) {
    return r >= 0 && r < H && c >= 0 && c < W;
}

vector<string> generateMaze(int rows, int cols, unsigned seed = std::random_device{}()) {
    // Ensure odd dimensions for walls between cells
    int H = (rows % 2 == 0 ? rows + 1 : rows);
    int W = (cols % 2 == 0 ? cols + 1 : cols);

    vector<string> g(H, string(W, '#'));
    // Make all cell positions (odd, odd) passage; walls remain '#'
    for (int r = 1; r < H; r += 2)
        for (int c = 1; c < W; c += 2)
            g[r][c] = ' ';

    // DFS stack from a random odd-odd cell
    mt19937 rng(seed);
    vector<Cell> stack;
    int sr = 1, sc = 1;
    stack.push_back({sr, sc});

    vector<vector<bool>> vis(H, vector<bool>(W, false));
    vis[sr][sc] = true;

    while (!stack.empty()) {
        auto [r, c] = stack.back();

        // collect unvisited neighbors 2 cells away
        vector<int> dirs = {0,1,2,3};
        shuffle(dirs.begin(), dirs.end(), rng);

        bool progressed = false;
        for (int k : dirs) {
            int nr = r + DR[k], nc = c + DC[k];
            if (inBounds(nr, nc, H, W) && !vis[nr][nc] && g[nr][nc] == ' ') {
                // Carve wall between (r,c) and (nr,nc)
                g[r + DR[k]/2][c + DC[k]/2] = ' ';
                vis[nr][nc] = true;
                stack.push_back({nr, nc});
                progressed = true;
                break;
            }
        }
        if (!progressed) stack.pop_back();
    }

    // Place start (S) and exit (E) on passages
    g[1][1] = 'S';
    // Find a far edge cell for exit
    int er = H - 2, ec = W - 2;
    // ensure it's an open cell
    if (g[er][ec] == '#') {
        // search backwards for nearest passage
        for (int r = H - 2; r >= 1; --r) {
            bool done = false;
            for (int c = W - 2; c >= 1; --c) {
                if (g[r][c] == ' ') { er = r; ec = c; done = true; break; }
            }
            if (done) break;
        }
    }
    g[er][ec] = 'E';

    return g;
}

void draw(const vector<string>& g, int pr, int pc) {
    // Clear screen (ANSI). If Windows cmd without ANSI, it will just print normally.
    cout << "\x1b[2J\x1b[H";
    for (int r = 0; r < (int)g.size(); ++r) {
        for (int c = 0; c < (int)g[0].size(); ++c) {
            if (r == pr && c == pc) cout << 'P';
            else cout << g[r][c];
        }
        cout << '\n';
    }
    cout << "\nControls: W/A/S/D then Enter. Reach 'E' to win. Q to quit.\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Maze size (odd numbers recommended; function will adjust)
    int rows = 21; // height
    int cols = 39; // width

    auto maze = generateMaze(rows, cols);

    // Find start S and exit E
    int sr = -1, sc = -1, er = -1, ec = -1;
    for (int r = 0; r < (int)maze.size(); ++r) {
        for (int c = 0; c < (int)maze[0].size(); ++c) {
            if (maze[r][c] == 'S') { sr = r; sc = c; }
            if (maze[r][c] == 'E') { er = r; ec = c; }
        }
    }
    if (sr == -1 || sc == -1 || er == -1 || ec == -1) {
        cerr << "Maze generation error: missing S or E.\n";
        return 1;
    }

    int pr = sr, pc = sc; // player position

    while (true) {
        draw(maze, pr, pc);
        if (pr == er && pc == ec) {
            cout << "\n🎉 You reached the exit! GG!\n";
            break;
        }

        cout << "> ";
        string cmd;
        if (!getline(cin, cmd)) break;
        if (cmd.empty()) continue;

        char ch = tolower(cmd[0]);
        if (ch == 'q') {
            cout << "Quit.\n";
            break;
        }

        int nr = pr, nc = pc;
        if (ch == 'w') nr--;
        else if (ch == 's') nr++;
        else if (ch == 'a') nc--;
        else if (ch == 'd') nc++;

        // bounds + wall check
        if (nr >= 0 && nr < (int)maze.size() &&
            nc >= 0 && nc < (int)maze[0].size() &&
            maze[nr][nc] != '#') {
            pr = nr; pc = nc;
        }
    }

    return 0;
}
