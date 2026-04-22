#ifndef GAMEENTRY_H
#define GAMEENTRY_H

#include <QString>
#include "gamerequirements.h"

/**
 * @class GameEntry
 * @brief Represents a single game with its title and system requirements
 */
class GameEntry
{
public:
    GameEntry() = default;
    explicit GameEntry(const QString& title);
    ~GameEntry() = default;

    // Accessors
    const QString& getTitle() const { return title; }
    const GameRequirements& getRequirements() const { return requirements; }
    GameRequirements& getRequirements() { return requirements; }

    void setTitle(const QString& newTitle) { title = newTitle; }
    void setRequirements(const GameRequirements& req) { requirements = req; }

    // Helper methods
    QString getDisplayName() const { return title; }

private:
    QString title;
    GameRequirements requirements;
};

#endif // GAMEENTRY_H
