#include <SFML/Graphics.hpp>


class Cursor {
private:
    int x;
    int y;

public:

    Cursor() : x(1), y(1) {}

    void moveLeft() {
        if (x > 0) x--;
    }
    void moveRight() {
        if (x < 2) x++;
    }
    void moveUp() {
        if (y > 0) y--;
    }
    void moveDown() {
        if (y < 2) y++;
    }

    int getX() const { return x; }
    int getY() const { return y; }

    void reset() {
        x = 1;
        y = 1;
    }
};


class Gamespace {       //game logic
private:

    char state[4][4] = {
        {' ',' ',' ',' '},
        {' ',' ',' ',' '},
        {' ',' ',' ',' '},
        {' ',' ',' ',' '}
    }; //the grid for marking x and o

public:
    Gamespace() = default;

    bool isCellEmpty(int x, int y) const {
        return state[y][x] == ' ';
    }

    void setCell(int x, int y, char value) {
        state[y][x] = value;
    }

    char getCell(int x, int y) const {
        return state[y][x];
    }

    char checkWinner() const {
        // Check row
        for (int i = 0; i < 3; i++) {
            if (state[i][0] != ' ' && state[i][0] == state[i][1] && state[i][1] == state[i][2]) {
                return state[i][0];
            }
        }

        // Check column
        for (int i = 0; i < 3; i++) {
            if (state[0][i] != ' ' && state[0][i] == state[1][i] && state[1][i] == state[2][i]) {
                return state[0][i];
            }
        }

        // Check diagonal
        if (state[0][0] != ' ' && state[0][0] == state[1][1] && state[1][1] == state[2][2]) {
            return state[0][0];
        }
        if (state[0][2] != ' ' && state[0][2] == state[1][1] && state[1][1] == state[2][0]) {
            return state[0][2];
        }

        return ' ';
    }

    void reset() {
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++)
                state[i][j] = ' ';
        }
    }

};


class Drawing{
private:
    sf::RectangleShape circle;
    sf::RectangleShape line;
    sf::RectangleShape cursor;

public:
    Drawing() {
        //circle.setPointCount(60);
    }

    void X(float size, float width, float posi_x, float posi_y, sf::RenderWindow &window) {
        line.setSize({ size, width });
        line.setOrigin(line.getGeometricCenter());
        line.setFillColor(sf::Color(255, 0, 0));
        line.setPosition({ posi_x, posi_y });
        line.setRotation(sf::degrees(45.f));
        window.draw(line);
        line.setRotation(sf::degrees(-45.f));
        window.draw(line);
    }

    void O(float size, float width, float posi_x, float posi_y, sf::RenderWindow &window) {
        //circle.setRadius(size / 2);
        circle.setOrigin(circle.getGeometricCenter());
        circle.setFillColor(sf::Color::Transparent);
        circle.setOutlineColor(sf::Color(52, 204, 255));
        circle.setOutlineThickness(-width);
        circle.setPosition({ posi_x, posi_y });
        window.draw(circle);
    }

    void Win_line(float size, float width, float posi_x, float posi_y, float angle, float scale, sf::RenderWindow &window) {
        line.setSize({ size * scale, width });
        line.setOrigin(line.getGeometricCenter());
        line.setFillColor(sf::Color::White);
        line.setPosition({ posi_x, posi_y });
        line.setRotation(sf::degrees(angle));
        window.draw(line);
    }

    void Cursor(float size, float width, float posi_x, float posi_y, sf::RenderWindow &window) {
        cursor.setSize({ size, size });
        cursor.setOrigin(cursor.getGeometricCenter());
        cursor.setFillColor(sf::Color::Transparent);
        cursor.setOutlineColor(sf::Color::White);
        cursor.setOutlineThickness(-width);
        cursor.setPosition({ posi_x, posi_y });
        window.draw(cursor);
    }

    void Grid(float space, float width, float posi_x, float posi_y, sf::RenderWindow &window) {
        line.setSize({ space * 3, width });
        line.setOrigin(line.getGeometricCenter());
        line.setFillColor(sf::Color(128, 128, 128));

        // Horizontal lines
        line.setRotation(sf::degrees(0.f));
        line.setPosition({ posi_x, posi_y - space / 2 });
        window.draw(line);
        line.setPosition({ posi_x, posi_y + space / 2 });
        window.draw(line);

        // Vertical lines
        line.setRotation(sf::degrees(90.f));
        line.setPosition({ posi_x - space / 2, posi_y });
        window.draw(line);
        line.setPosition({ posi_x + space / 2, posi_y });
        window.draw(line);
    }
};


class Game {
private:
    Gamespace gs;
    Cursor cursor;
    Drawing draw;
    bool turn;           // true for X, false for O
    char winner;
    int moves;

public:
    Game() : turn(true), winner(' '), moves(0) {}

   
    void Inputs(sf::Event::KeyPressed key) {
        if (winner == ' ') {
            if (key.scancode == sf::Keyboard::Scancode::W) 
                cursor.moveUp();
            else if (key.scancode == sf::Keyboard::Scancode::A)
                cursor.moveLeft();
            else if (key.scancode == sf::Keyboard::Scancode::S) 
                cursor.moveDown();
            else if (key.scancode == sf::Keyboard::Scancode::D)
                cursor.moveRight();
           

            if (key.scancode == sf::Keyboard::Scancode::Space && gs.isCellEmpty(cursor.getX(), cursor.getY())) {
                moves++;
                gs.setCell(cursor.getX(), cursor.getY(), turn ? 'X' : 'O');
                winner = gs.checkWinner();
                if (winner == ' ' && moves >= 9) {
                    winner = 'D'; // Draw
                }

                turn = !turn;
            }
        }

        if (key.scancode == sf::Keyboard::Scancode::Escape) {
            reset();
        }

    }

    void render(sf::RenderWindow &window) {

        window.clear(sf::Color::Black); //background color would be black 

        // Calculate dimensions
        float window_w = window.getView().getSize().x;
        float window_h = window.getView().getSize().y;
        float window_min = (window_w < window_h) ? window_w : window_h;

        // Parameters for drawing
        float space = 0.3f * window_min;
        float size = 0.8f * space;
        float width = 0.1f * size;

        // Draw grid, the two vertical and horizontal lines 
        draw.Grid(space,width / 4, window_w / 2, window_h / 2, window);

        // Draw X's and O's
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                float pos_x = window_w / 2 + space * (i - 1);
                float pos_y = window_h / 2 + space * (j - 1);

                if (gs.getCell(i, j) == 'O') {
                    draw.O(size, width, pos_x, pos_y, window);
                }
                else if (gs.getCell(i, j) == 'X') {
                    draw.X(size, width, pos_x, pos_y, window);
                }
            }
        }

        // Draw winning line if there's a winner
        if (winner != ' ' && winner != 'D') {
            for (int i = 0; i < 3; i++) {
                
                // Horizontal win
                if (gs.getCell(0, i) == winner && gs.getCell(1, i) == winner && gs.getCell(2, i) == winner) {
                    draw.Win_line(space * 3, width / 2, window_w / 2, window_h / 2 + space * (i - 1), 0.f, 1.f, window);
                }

                // Vertical win
                if (gs.getCell(i, 0) == winner && gs.getCell(i, 1) == winner && gs.getCell(i, 2) == winner) {
                    draw.Win_line(space * 3, width / 2, window_w / 2 + space * (i - 1), window_h / 2, 90.f, 1.f, window);
                }
            }

            // Diagonal wins

            if (gs.getCell(0, 0) == winner && gs.getCell(1, 1) == winner && gs.getCell(2, 2) == winner) {
                draw.Win_line(space * 3, width / 2, window_w / 2, window_h / 2, 45.f, 1.4f, window);
            }

            if (gs.getCell(2, 0) == winner && gs.getCell(1, 1) == winner && gs.getCell(0, 2) == winner) {
                draw.Win_line(space * 3, width / 2, window_w / 2, window_h / 2, -45.f, 1.4f, window);
            }
        }

        // Draw cursor if game is still ongoing
        if (winner == ' ' && winner != 'D') {
            float cursor_x = window_w / 2 + space * (cursor.getX() - 1);
            float cursor_y = window_h / 2 + space * (cursor.getY() - 1);
            draw.Cursor(space, width / 2, cursor_x, cursor_y, window);
        }

        window.display();
    }

    void reset() {
        gs.reset();
        cursor.reset();
        turn = true;
        winner = ' ';
        moves = 0;
    }

};


int main() {

    sf::RenderWindow window(sf::VideoMode({ 800, 800 }), "Tic Tac Toe");
    Game game;

    while (window.isOpen()) {
        while (auto event = window.pollEvent()) {
            if (auto *key = event->getIf<sf::Event::KeyPressed>()) {
                game.Inputs(*key);
               }
            else if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        game.render(window);
    }

    return 0;
}