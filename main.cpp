#include <algorithm>
#include <iostream>
#include <random>
#include <thread>
#include <vector>
#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <utility>

std::random_device rd;
std::mt19937 gen(rd());

class Cell {
    private:
    char m_state;
    public:
    Cell() {
        m_state = char(219);
    }
    char getState() {
        return m_state;
    }
    void setState(char state) {
        m_state = state;
    }
};
class Maze {
    public:
    int m_height;
    int m_width;
    std::vector<std::vector<Cell>> m_board;
    public:
    Maze(int width, int height) {
        if (width > 0 && height > 0 && width == height && width % 2 ==1) {
            m_width = width;
            m_height = height;
            std::vector<Cell> row;
            for (int x = 0; x < m_width; x++) {
                for (int y = 0; y < m_height; y++) {
                    Cell tempCell;
                    row.push_back(tempCell);
                }
                m_board.push_back(row);
                row.clear();
            }
        }
        else {
            std::cout<< "Invalid Maze Dimensions"<<std::endl;
        }
    }

    void displayMaze() {
        for (int x = 0; x < m_width; x++) {
            for (int y = 0; y < m_height; y++) {
                std::cout << m_board[x][y].getState();
            }
            std::cout << std::endl;
        }
    }

    void generateMaze(int x, int y) {
        m_board[x][y].setState(' ');
        std::vector<std::pair<int, int>> directions{{0,-2},{0,2},{2,0},{-2,0}};
        std::shuffle(directions.begin(), directions.end(), gen);
        for (auto dir : directions) {
            int nextX = x + dir.first;
            int nextY = y + dir.second;
            if (nextX >= 0 && nextX < m_width  &&
                nextY >= 0 && nextY < m_height &&
                m_board[nextX][nextY].getState() == char(219)) {
                m_board[x +dir.first/2][y +dir.second/2].setState(32);
                system("cls");
                displayMaze();
                std::this_thread::sleep_for(std::chrono::milliseconds(100));
                generateMaze(nextX,nextY);
            }
        }
    }

    void createMaze() {
        std::uniform_int_distribution<int> dist(2, m_board.size()-2);
        int startX=(dist(gen) % (m_width/2)) * 2 +1;
        int startY=(dist(gen) % (m_height /2)) * 2 +1;
        generateMaze(startX,startY);
        m_board[m_height-1][1].setState('E');
        m_board[0][m_width-2].setState('S');
        system("cls");
        displayMaze();
    }
};


int main() {
    Maze myMaze(25,25);
    myMaze.displayMaze();
    myMaze.createMaze();
    system("pause");
    return 0;
}