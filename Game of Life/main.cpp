#include <iostream>
#include <vector>
#include <utility>
#include <raylib.h>
#include <random>

constexpr int WINDOW_WIDTH{ 750 };
constexpr int WINDOW_HEIGHT{ 750 };
constexpr Color GREY{ 29,29,29,255 };
constexpr int CELL_SIZE{ 25 };
constexpr int RANDOM_THRESHOLD{ 4 };
int FPS{ 12 };

std::random_device rd;
std::mt19937 gen(rd());
std::uniform_int_distribution<> dist(0, RANDOM_THRESHOLD);

class Grid
{
private:
	int m_rows{};
	int m_columns{};
	int m_cellSize{};
	std::vector<std::vector<int>> m_cells;
	Color m_alive{ 0,255,0,255 };
	Color m_dead{ 55,55,55,255 };

public:
	Grid(int width, int height, int cellSize)
		: m_rows{ height / cellSize }, m_columns{ width / cellSize },
		m_cellSize{ cellSize }, m_cells( m_rows, std::vector<int>(m_columns, 0) )
	{
	}

	void fillRandom()
	{
		int randomValue{};

		for (int row = 0; row < m_rows; row++)
		{
			for (int col = 0; col < m_columns; col++)
			{
				randomValue = dist(gen);
				m_cells[row][col] = (randomValue == RANDOM_THRESHOLD) ? 1 : 0;
			}
		}
	}

	void toggleCell(int row, int col)
	{
		if (isWithinBound(row, col))
		{
			m_cells[row][col] = !m_cells[row][col];
		}
	}

	void clear()
	{
		for (int row = 0; row < m_rows; row++)
		{
			for (int col = 0; col < m_columns; col++)
			{
				m_cells[row][col] = 0;
			}
		}
	}

	bool isWithinBound(int row, int col) const
	{
		if (row >= 0 && row < m_rows && col >= 0 && col < m_columns)
		{
			return true;
		}
		return false;
	}

	void setValue(int row, int col, int value)
	{
		if (isWithinBound(row, col))
		{
			m_cells[row][col] = value;
		}
	}

	int getValue(int row, int col) const
	{
		if (isWithinBound(row, col))
		{
			return m_cells[row][col];
		}
		return 0;
	}

	int getRows() const { return m_rows; }

	int getColumns() const { return m_columns; }

	void draw() const
	{
		for (int row = 0; row < m_rows; row++)
		{
			for (int column = 0; column < m_columns; column++)
			{
				DrawRectangle(column * m_cellSize, row * m_cellSize,
					m_cellSize - 1, m_cellSize - 1, (m_cells[row][column]) ? m_alive : m_dead);
			}
	    }
	}
};

class Simulation
{
private:
	Grid grid;
	Grid tempGrid;
	bool run{ false };

public:
	Simulation(int width, int height, int cellSize)
		: grid{ width, height, cellSize }, tempGrid{ width, height, cellSize }
	{
	}

	void update()
	{
		int liveNeighbors{};
		int cellValue{};

		if (isRunning())
		{
			for (int row = 0; row < grid.getRows(); row++)
			{
				for (int col = 0; col < grid.getColumns(); col++)
				{
					liveNeighbors = countLiveNeighbors(row, col);
					cellValue = grid.getValue(row, col);

					if (cellValue == 1)
					{
						if (liveNeighbors > 3 || liveNeighbors < 2)
						{
							tempGrid.setValue(row, col, 0);
						}
						else
						{
							tempGrid.setValue(row, col, 1);
						}
					}
					else
					{
						if (liveNeighbors == 3)
						{
							tempGrid.setValue(row, col, 1);
						}
						else
						{
							tempGrid.setValue(row, col, 0);
						}
					}
				}
			}

			std::swap(grid, tempGrid);
		}
	}

	void toggleCell(int row, int col)
	{
		if (!isRunning())
		{
			grid.toggleCell(row, col);
		}
	}

	bool isRunning() const { return run; }

	void start() { run = true; }

	void stop() { run = false; }

	void clearGrid()
	{
		if (!isRunning())
		{
			grid.clear();
		}
	}

	void randomFill()
	{
		if (!isRunning())
		{
			grid.fillRandom();
		}
	}

	int countLiveNeighbors(int row, int col) const
	{
		int liveNeighbors{};
		std::vector<std::pair<int, int>> neighborOffsets {
			{-1, 0}, { 1, 0}, {0, 1}, {0,-1},
			{-1,-1}, {-1, 1}, {1,-1}, {1, 1}
		};

		int neighborRow{};
		int neighborColumn{};

		for (const auto& offset : neighborOffsets)
		{
			neighborRow = (row + offset.first + grid.getRows()) % grid.getRows();
			neighborColumn = (col + offset.second + grid.getColumns()) % grid.getColumns();
			liveNeighbors += grid.getValue(neighborRow, neighborColumn);
		}

		return liveNeighbors;
	}

	void setCellValue(int row, int col, int value)
	{
		grid.setValue(row, col, value);
	}

	void draw() const
	{
		grid.draw();
	}
};

class Game
{
private:
	Simulation sim{ WINDOW_WIDTH,WINDOW_HEIGHT,CELL_SIZE };
	Vector2 mousePosition{};
	int row{};
	int col{};

public:
	void update()
	{
		if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
		{
			mousePosition = GetMousePosition();
			row = mousePosition.y / CELL_SIZE;
			col = mousePosition.x / CELL_SIZE;
			sim.toggleCell(row, col);
		}

		if (IsKeyPressed(KEY_ENTER))
		{
			sim.start();
			SetWindowTitle("Game of Life is running ...");
		}
		else if (IsKeyPressed(KEY_SPACE))
		{
			sim.stop();
			SetWindowTitle("Game of Life has stopped.");
		}
		else if (IsKeyDown(KEY_W))
		{
			FPS += 2;
			SetTargetFPS(FPS);
		}
		else if (IsKeyDown(KEY_S))
		{
			if (FPS > 5)
			{
				FPS -= 2;
				SetTargetFPS(FPS);
			}
		}
		else if (IsKeyPressed(KEY_R))
		{
			sim.randomFill();
		}
		else if (IsKeyPressed(KEY_C))
		{
			sim.clearGrid();
		}

		sim.update();
	}

	void draw() const
	{
		sim.draw();
	}
};

int main()
{
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Game of Life");
    SetTargetFPS(FPS);

	Game game{};

    while (!WindowShouldClose())
    {
		game.update();

        BeginDrawing();
        ClearBackground(GREY);
		game.draw();

        EndDrawing();
    }

    CloseWindow();
    return 0;
}