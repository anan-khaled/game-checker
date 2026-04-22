#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "hardwareinfo.h"
#include "requirementchecker.h"
#include "gamedatabase.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QComboBox>
#include <QTextEdit>
#include <QGroupBox>
#include <QMessageBox>
#include <QScrollArea>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    
    // Initialize backend components
    hardwareInfo = std::make_unique<HardwareInfo>();
    hardwareInfo->detectHardware();
    
    // Initialize game database
    auto& database = GameDatabase::getInstance();
    database.initializeDefaultGames();
    
    // Initialize requirement checker
    requirementChecker = std::make_unique<RequirementChecker>(*hardwareInfo);
    
    // Setup UI and connections
    setupUI();
    setupConnections();
    
    // Display initial information
    populateGameList();
    displaySystemInfo();
    
    // Configure window
    setWindowTitle("Game Requirements Checker");
    setGeometry(100, 100, 1200, 900);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::setupUI()
{
    // This method ensures the UI from the .ui file is properly initialized
    // The ui->setupUi() call already handles this from the designer
}

void MainWindow::setupConnections()
{
    // Find and connect UI elements if they exist in the .ui file
    // These connections will link user actions to slot methods
    auto searchButton = findChild<QPushButton*>("searchButton");
    if (searchButton) {
        connect(searchButton, &QPushButton::clicked, this, &MainWindow::onSearchButtonClicked);
    }
    
    auto gameCombo = findChild<QComboBox*>("gameComboBox");
    if (gameCombo) {
        connect(gameCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
                this, &MainWindow::onGameSelectionChanged);
    }
    
    auto resetButton = findChild<QPushButton*>("resetButton");
    if (resetButton) {
        connect(resetButton, &QPushButton::clicked, this, &MainWindow::onResetButtonClicked);
    }
    
    // Connect search box for game filtering
    auto searchBox = findChild<QLineEdit*>("gameSearchBox");
    if (searchBox) {
        connect(searchBox, &QLineEdit::textChanged, this, &MainWindow::onGameSearchTextChanged);
    }
}

void MainWindow::populateGameList()
{
    auto gameCombo = findChild<QComboBox*>("gameComboBox");
    if (!gameCombo) return;
    
    gameCombo->clear();
    gameCombo->addItem("Select a game...");
    
    auto& database = GameDatabase::getInstance();
    const auto& games = database.getAllGames();
    
    for (const auto& pair : games) {
        gameCombo->addItem(pair.second->getTitle());
    }
}

void MainWindow::displaySystemInfo()
{
    // Create system info text
    QString systemInfo;
    systemInfo += "=== SYSTEM INFORMATION ===\n\n";
    systemInfo += "CPU: " + hardwareInfo->getCpuDescription() + "\n";
    systemInfo += "GPU: " + hardwareInfo->getGpuDescription() + "\n";
    systemInfo += "RAM: " + hardwareInfo->getRamDescription() + "\n";
    systemInfo += "Disk: " + hardwareInfo->getDiskDescription() + "\n";
    
    // Display in system info text edit if it exists
    auto sysInfoText = findChild<QTextEdit*>("systemInfoText");
    if (sysInfoText) {
        sysInfoText->setText(systemInfo);
        sysInfoText->setReadOnly(true);
    }
}

void MainWindow::onSearchButtonClicked()
{
    auto gameCombo = findChild<QComboBox*>("gameComboBox");
    if (!gameCombo || gameCombo->currentIndex() <= 0) {
        QMessageBox::warning(this, "Selection Required", "Please select a game first.");
        return;
    }
    
    QString selectedGame = gameCombo->currentText();
    auto result = requirementChecker->checkGameRequirements(selectedGame);
    displayCompatibilityResult(result);
}

void MainWindow::onGameSelectionChanged(int index)
{
    if (index <= 0) {
        clearResults();
    } else {
        auto gameCombo = findChild<QComboBox*>("gameComboBox");
        QString selectedGame = gameCombo->currentText();
        auto result = requirementChecker->checkGameRequirements(selectedGame);
        displayCompatibilityResult(result);
    }
}

void MainWindow::onResetButtonClicked()
{
    auto gameCombo = findChild<QComboBox*>("gameComboBox");
    if (gameCombo) {
        gameCombo->setCurrentIndex(0);
    }
    clearResults();
}

void MainWindow::displayCompatibilityResult(const CompatibilityResult& result)
{
    // Display results in the result text area
    auto resultText = findChild<QTextEdit*>("resultText");
    if (!resultText) return;
    
    QString displayText;
    
    // Show system specs first
    displayText += "=== YOUR SYSTEM ===\n";
    displayText += "CPU: " + hardwareInfo->getCpuDescription() + "\n";
    displayText += "GPU: " + hardwareInfo->getGpuDescription() + "\n";
    displayText += "RAM: " + hardwareInfo->getRamDescription() + "\n";
    displayText += "Disk: " + hardwareInfo->getDiskDescription() + "\n\n";
    
    // Show compatibility report
    displayText += result.getDetailedReport();
    
    resultText->setText(displayText);
    resultText->setReadOnly(true);
}

void MainWindow::clearResults()
{
    auto resultText = findChild<QTextEdit*>("resultText");
    if (resultText) {
        resultText->clear();
    }
}

void MainWindow::onGameSearchTextChanged(const QString& text)
{
    auto gameCombo = findChild<QComboBox*>("gameComboBox");
    if (!gameCombo) return;
    
    // Clear current items except the placeholder
    gameCombo->blockSignals(true);
    gameCombo->clear();
    gameCombo->addItem("Select a game...");
    
    // Get all games from database
    auto& database = GameDatabase::getInstance();
    const auto& games = database.getAllGames();
    
    // Filter and add matching games
    QString searchText = text.toLower();
    for (const auto& pair : games) {
        QString gameTitle = pair.second->getTitle().toLower();
        if (gameTitle.contains(searchText) || searchText.isEmpty()) {
            gameCombo->addItem(pair.second->getTitle());
        }
    }
    
    gameCombo->blockSignals(false);
}

