#ifndef GAMEDATABASE_H
#define GAMEDATABASE_H

#include <QString>
#include <map>
#include <memory>
#include "gameentry.h"

/**
 * @class GameDatabase
 * @brief Manages a collection of games and their system requirements
 *
 * Singleton pattern - provides centralized access to all game data
 */
class GameDatabase
{
public:
    // Singleton access
    static GameDatabase& getInstance();

    // Game management
    void addGame(const std::shared_ptr<GameEntry>& game);
    std::shared_ptr<GameEntry> findGameByTitle(const QString& title) const;
    std::shared_ptr<GameEntry> findGameByTitleCI(const QString& title) const; // Case-insensitive search
    
    // Getters
    const std::map<QString, std::shared_ptr<GameEntry>>& getAllGames() const { return games; }
    int getGameCount() const { return games.size(); }
    
    // Initialize database with default games
    void initializeDefaultGames();

private:
    // Private constructor for singleton
    GameDatabase() = default;
    ~GameDatabase() = default;

    // Prevent copying
    GameDatabase(const GameDatabase&) = delete;
    GameDatabase& operator=(const GameDatabase&) = delete;

    std::map<QString, std::shared_ptr<GameEntry>> games;  // Key: game title
};

#endif // GAMEDATABASE_H
