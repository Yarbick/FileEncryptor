#include "MainWindow.h"
#include "ui_MainWindow.h"


MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);

    // Инициализация modeButtonGroup
    modeButtonGroup = new QButtonGroup(this);
    modeButtonGroup->setExclusive(true);
    modeButtonGroup->addButton(ui->encryptPushButton);
    modeButtonGroup->addButton(ui->decryptPushButton);
    ui->encryptPushButton->setChecked(true);

    // Инициализация keyInputContainerAnimation и keyInputWidget
    ui->keyInputWidget->setMaximumHeight(0);
    keyInputContainerAnimation = new QPropertyAnimation(ui->keyInputWidget, "maximumHeight", this);
    keyInputContainerAnimation->setDuration(220);
    keyInputContainerAnimation->setEasingCurve(QEasingCurve::InOutCubic);

    // Инициализация карточек алгоритмов
    for (QFrame *card: {ui->cardDA, ui->cardTA, ui->cardSTA}) {
        card->setCursor(Qt::PointingHandCursor);
        card->installEventFilter(this);
    }
    selectAlgorithmCard(AlgorithmType::STA);

    // Привязка слотов
    // Кнопки обзора
    connect(ui->fileInputPushButton, &QPushButton::clicked, this, &MainWindow::onFileInputPushButtonClicked);
    connect(ui->dirInputPushButton, &QPushButton::clicked, this, &MainWindow::onDirInputPushButtonClicked);
    // Кнопки переключения режима
    connect(ui->decryptPushButton, &QPushButton::toggled, this, &MainWindow::onModeButtonGroupToggled);
    // Кнопка запуска
    connect(ui->runPushButton, &QPushButton::clicked, this, &MainWindow::onRunPushButtonClicked);
}


MainWindow::~MainWindow() {
    delete ui;
}


void MainWindow::onFileInputPushButtonClicked() {
    const QString filepath = QFileDialog::getOpenFileName(this, "Выберите файл для обработки");

    if (filepath.isEmpty()) return;
    ui->fileInputLineEdit->setText(filepath);

    // Дополнительно выбирается режим расшифровки для файлов .fenc
    if (QFileInfo(filepath).suffix() == QString::fromStdString(ENCRYPTED_FILE_EXTENSION))
        ui->decryptPushButton->setChecked(true);

    // Дополнительно подставляется директория выбранного файла
    if (ui->dirInputLineEdit->text().isEmpty())
        ui->dirInputLineEdit->setText(QFileInfo(filepath).absolutePath());
}


void MainWindow::onDirInputPushButtonClicked() {
    const QString dirpath = QFileDialog::getExistingDirectory(this, "Выберите папку для сохранения");

    if (!dirpath.isEmpty())
        ui->dirInputLineEdit->setText(dirpath);
}


void MainWindow::onModeButtonGroupToggled(const bool isDecrypt) const {
    // Запуск анимации
    keyInputContainerAnimation->stop();
    keyInputContainerAnimation->setStartValue(ui->keyInputWidget->maximumHeight());
    keyInputContainerAnimation->setEndValue(isDecrypt ? 56 : 0);
    keyInputContainerAnimation->start();
}


bool MainWindow::eventFilter(QObject *watched, QEvent *event) {
    if (watched == ui->cardDA || watched == ui->cardTA || watched == ui->cardSTA) {
        auto card = qobject_cast<QFrame *>(watched);
        if (event->type() == QEvent::MouseButtonPress) {
            // Смена стилей
            card->setProperty("pressed", true);
            card->style()->unpolish(card);
            card->style()->polish(card);
        }
        if (event->type() == QEvent::MouseButtonRelease) {
            // Смена стилей
            card->setProperty("pressed", false);
            card->style()->unpolish(card);
            card->style()->polish(card);

            // Выбор карт
            if (watched == ui->cardDA) selectAlgorithmCard(AlgorithmType::DA);
            if (watched == ui->cardTA) selectAlgorithmCard(AlgorithmType::TA);
            if (watched == ui->cardSTA) selectAlgorithmCard(AlgorithmType::STA);
            return true;
        }
    }

    return QMainWindow::eventFilter(watched, event);
}


void MainWindow::selectAlgorithmCard(const AlgorithmType &algorithm) {
    selectedAlgorithm = algorithm;

    ui->cardDA->setProperty("selected", algorithm == AlgorithmType::DA);
    ui->cardTA->setProperty("selected", algorithm == AlgorithmType::TA);
    ui->cardSTA->setProperty("selected", algorithm == AlgorithmType::STA);

    for (QFrame *card: {ui->cardDA, ui->cardTA, ui->cardSTA}) {
        card->style()->unpolish(card);
        card->style()->polish(card);
    }
}


void MainWindow::onRunPushButtonClicked() {
    // Определение путей
    const QString inQStr = ui->fileInputLineEdit->text().trimmed();
    const QString outQStr = ui->dirInputLineEdit->text().trimmed();
    if (inQStr.isEmpty()) {
        QMessageBox::warning(this, "Внимание", "Укажите путь к файлу для обработки!");
        return;
    }
    if (outQStr.isEmpty()) {
        QMessageBox::warning(this, "Внимание", "Укажите путь к папке для сохранения!");
        return;
    }
    const std::filesystem::path inFilepath(inQStr.toStdWString());
    const std::filesystem::path outDirpath(outQStr.toStdWString());

    // Определение режима
    const ModeType mode = ui->decryptPushButton->isChecked() ? ModeType::DECRYPT : ModeType::ENCRYPT;
    // Сборка запроса
    const Query query = {selectedAlgorithm, mode};

    // Сборка файлового пакета
    FilePacket mainFilePacket;
    // Определение ключа (если дешифровка)
    if (mode == ModeType::DECRYPT) {
        const QString keyQStr = ui->keyInputLineEdit->text().trimmed();
        if (keyQStr.isEmpty()) {
            QMessageBox::warning(this, "Внимание", "Введите ключ для расшифровки!");
            return;
        }
        mainFilePacket.params["mainKey"] = keyQStr.toStdString();
    }

    // Запуск процесса
    const ProcessResponse processResponse = Core::processQuery(inFilepath, outDirpath, mainFilePacket, query);

    // Вывод результата
    if (processResponse.isSuccess) {
        QString result = "Файл успешно обработан!";
        if (mode == ModeType::ENCRYPT) {
            result += "\nКлюч для расшифровки алгоритма был скопирован к вам в буфер обмена.";
            QApplication::clipboard()->setText(QString::fromStdString(processResponse.params.at("mainKey")));
        }

        QMessageBox::information(this, "Успех", result);
    } else {
        QMessageBox::critical(this, "Ошибка", QString::fromStdString(processResponse.message));
    }
}
