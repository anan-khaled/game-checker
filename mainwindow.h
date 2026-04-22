#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <memory>

class HardwareInfo;
class RequirementChecker;
class CompatibilityResult;
class QLineEdit;
class QPushButton;
class QComboBox;
class QTextEdit;
class QLabel;

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void onSearchButtonClicked();
    void onGameSelectionChanged(int index);
    void onResetButtonClicked();
    void onGameSearchTextChanged(const QString& text);

private:
    Ui::MainWindow *ui;
    std::unique_ptr<HardwareInfo> hardwareInfo;
    std::unique_ptr<RequirementChecker> requirementChecker;

    void setupUI();
    void setupConnections();
    void populateGameList();
    void displaySystemInfo();
    void displayCompatibilityResult(const CompatibilityResult& result);
    void clearResults();
};

#endif // MAINWINDOW_H
