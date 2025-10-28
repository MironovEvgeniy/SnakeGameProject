#include "SaveRecords.h"
#include "Game.h"
#include <fstream>
#include <algorithm>
#include <vector>

namespace SnakeGame
{
    bool SerializeGame(const Game& game)
    {
        std::ofstream file(RECORDS_TABLE_FILE);
        if (file.is_open())
        {
           for (const auto& record : game.recordsTable)
           {
              file << record.first << " " << record.second << std::endl;
           }

           file.close();
           return true;
        }
        return false;
    }

    bool DeserializeGame(Game& game)
    {
        std::ifstream file(RECORDS_TABLE_FILE);
        if (file.is_open())
        {
           game.recordsTable.clear();

           std::string name;
           int score;
           while (file >> name >> score)
           {
              game.recordsTable[name] = score;
           }
           file.close();
           SortRecords(game);
           return true;
        }
        return false;
    }

    void SortRecords(Game& game)
    {
        game.sortedRecordsTable.clear();

        for (const auto& record : game.recordsTable)
        {
            game.sortedRecordsTable.insert(std::make_pair(record.second, record.first));
        }
    }
}