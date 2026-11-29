#pragma once

#include "segments/shared/Constants.h"
#include "segments/shared/Types.h"
#include "segments/shared/DataStructs.h"
#include "segments/core/Core/Core.h"

#include <QMainWindow>
#include <QFileDialog>
#include <QFileInfo>
#include <QPushButton>
#include <QString>
#include <QButtonGroup>
#include <QPropertyAnimation>
#include <QEasingCurve>
#include <QFrame>
#include <QEvent>
#include <QMessageBox>
#include <QClipboard>
#include <QApplication>
#include <QStyle>

#include <filesystem>


QT_BEGIN_NAMESPACE
namespace Ui {
    class MainWindow;
}

QT_END_NAMESPACE


class MainWindow final : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

    ~MainWindow() override;

    bool eventFilter(QObject *watched, QEvent *event) override;

private slots:
    /**
     * @brief Обработка нажатия на кнопку "Обзор" для выбора файла с входными данными
     */
    void onFileInputPushButtonClicked();

    /**
     * @brief Обработка нажатия на кнопку "Обзор" для выбора папки, в которую сохранится результат
     */
    void onDirInputPushButtonClicked();

    /**
     * @brief Обработка нажатия на кнопки "Зашифровать" и "Расшифровать"
     */
    void onModeButtonGroupToggled(const bool isDecrypt) const;

    /**
     * @brief Обработка нажатия на кнопку "Запуск"
     */
    void onRunPushButtonClicked();

private:
    /// Указатель на все виджеты
    Ui::MainWindow *ui;

    /// Группа кнопок с режимами
    QButtonGroup *modeButtonGroup = nullptr;
    /// Анимация для выдвигающегося контейнера с ключом
    QPropertyAnimation *keyInputContainerAnimation = nullptr;

    /// Текущий выбранный алгоритм
    AlgorithmType selectedAlgorithm = AlgorithmType::STA;


    void selectAlgorithmCard(const AlgorithmType &algorithm);
};
