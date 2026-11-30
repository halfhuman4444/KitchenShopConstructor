#include "Gui.h"

#include <QApplication>
#include <QFileDialog>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QLineEdit>
#include <QListWidget>
#include <QMessageBox>
#include <QPushButton>
#include <QTextEdit>
#include <QWidget>

#include <exception>
#include <sstream>
#include <string>

#include "Appliance.h"
#include "KitchenCabinet.h"
#include "KitchenPlan.h"
#include "PrefixTree.h"

static std::string describePlan(const KitchenPlan& plan) {
    std::ostringstream text;

    text << "Kitchen size: " << plan.getSizeX() << " x "
         << plan.getSizeY() << " x " << plan.getSizeZ() << "\n\n";

    const auto& cabinets = plan.getCabinets();
    text << "Cabinets: " << cabinets.size() << "\n";
    for (std::size_t i = 0; i < cabinets.size(); ++i) {
        const KitchenCabinet& c = cabinets[i];
        text << "  " << i + 1 << ") " << c.getMaterial()
             << ", size " << c.getSizeX() << " " << c.getSizeY()
             << " " << c.getSizeZ()
             << ", pos " << c.getPosX() << " " << c.getPosY()
             << " " << c.getPosZ() << "\n";
    }

    const auto& appliances = plan.getAppliances();
    text << "\nAppliances: " << appliances.size() << "\n";
    for (std::size_t i = 0; i < appliances.size(); ++i) {
        const Appliance& a = appliances[i];
        text << "  " << i + 1 << ") " << a.getName()
             << (a.isTurnedOn() ? " [ON]" : " [OFF]")
             << ", size " << a.getSizeX() << " " << a.getSizeY()
             << " " << a.getSizeZ()
             << ", pos " << a.getPosX() << " " << a.getPosY()
             << " " << a.getPosZ() << "\n";
    }
    return text.str();
}

class MainWindow : public QWidget {
private:
    PrefixTree<KitchenPlan> shop;
    QLineEdit* searchEdit;
    QListWidget* kitchenList;
    QTextEdit* infoText;

    std::string currentName() const {
        QListWidgetItem* item = kitchenList->currentItem();
        if (item == nullptr) {
            return "";
        }
        return item->text().toStdString();
    }

    void showError(const std::exception& error) {
        QMessageBox::warning(this, "Warning",
                             QString::fromUtf8(error.what()));
    }

    bool hasSelection() {
        if (currentName().empty()) {
            QMessageBox::information(this, "Info", "Select a kitchen first.");
            return false;
        }
        return true;
    }

    bool confirm(const QString& question) {
        return QMessageBox::question(this, "Confirm", question)
               == QMessageBox::Yes;
    }

    void refreshList() {
        std::string prefix = searchEdit->text().toStdString();
        kitchenList->clear();
        for (const std::string& key : shop.keys()) {
            if (key.rfind(prefix, 0) == 0) {
                kitchenList->addItem(QString::fromStdString(key));
            }
        }
        showInfo();
    }

    void showInfo() {
        std::string name = currentName();
        if (name.empty()) {
            infoText->clear();
            return;
        }
        infoText->setPlainText(
                QString::fromStdString(describePlan(shop[name])));
    }

    void addKitchen() {
        bool ok = false;
        QString name = QInputDialog::getText(
                this, "Add kitchen", "Name:", QLineEdit::Normal, "", &ok);
        if (!ok || name.isEmpty()) {
            return;
        }
        QString sizes = QInputDialog::getText(
                this, "Add kitchen", "Size X Y Z:",
                QLineEdit::Normal, "", &ok);
        if (!ok) {
            return;
        }

        std::istringstream input(sizes.toStdString());
        double sx = 0, sy = 0, sz = 0;
        input >> sx >> sy >> sz;

        try {
            shop.add(name.toStdString(), KitchenPlan(sx, sy, sz));
            refreshList();
        } catch (const std::exception& error) {
            showError(error);
        }
    }

    void removeKitchen() {
        if (!hasSelection()) {
            return;
        }
        if (confirm("Remove the selected kitchen?")) {
            shop.remove(currentName());
            refreshList();
        }
    }

    void clearAll() {
        if (confirm("Remove ALL kitchens?")) {
            shop.clear();
            refreshList();
        }
    }

    void addCabinet() {
        if (!hasSelection()) {
            return;
        }
        bool ok = false;
        QString line = QInputDialog::getText(
                this, "Add cabinet",
                "Material, size X Y Z, position X Y Z:",
                QLineEdit::Normal, "", &ok);
        if (!ok) {
            return;
        }

        std::istringstream input(line.toStdString());
        std::string material;
        double sx = 0, sy = 0, sz = 0, px = 0, py = 0, pz = 0;
        input >> material >> sx >> sy >> sz >> px >> py >> pz;

        try {
            shop[currentName()].addCabinet(
                    KitchenCabinet(material, sx, sy, sz, px, py, pz));
            showInfo();
        } catch (const std::exception& error) {
            showError(error);
        }
    }

    void addAppliance() {
        if (!hasSelection()) {
            return;
        }
        bool ok = false;
        QString line = QInputDialog::getText(
                this, "Add appliance",
                "Name, size X Y Z, position X Y Z, on (1/0):",
                QLineEdit::Normal, "", &ok);
        if (!ok) {
            return;
        }

        std::istringstream input(line.toStdString());
        std::string name;
        double sx = 0, sy = 0, sz = 0, px = 0, py = 0, pz = 0;
        int turnedOn = 0;
        input >> name >> sx >> sy >> sz >> px >> py >> pz >> turnedOn;

        try {
            Appliance appliance(name, sx, sy, sz, px, py, pz);
            if (turnedOn == 1) {
                appliance.turnOn();
            }
            shop[currentName()].addAppliance(appliance);
            showInfo();
        } catch (const std::exception& error) {
            showError(error);
        }
    }

    void removeCabinet() {
        if (!hasSelection()) {
            return;
        }
        bool ok = false;
        int number = QInputDialog::getInt(
                this, "Remove cabinet", "Cabinet number:",
                1, 1, 1000, 1, &ok);
        if (!ok) {
            return;
        }
        if (!shop[currentName()].removeCabinet(number - 1)) {
            QMessageBox::information(this, "Info", "No such cabinet.");
        }
        showInfo();
    }

    void removeAppliance() {
        if (!hasSelection()) {
            return;
        }
        bool ok = false;
        int number = QInputDialog::getInt(
                this, "Remove appliance", "Appliance number:",
                1, 1, 1000, 1, &ok);
        if (!ok) {
            return;
        }
        if (!shop[currentName()].removeAppliance(number - 1)) {
            QMessageBox::information(this, "Info", "No such appliance.");
        }
        showInfo();
    }

    void checkKitchen() {
        if (!hasSelection()) {
            return;
        }
        if (shop[currentName()].checkConditions()) {
            QMessageBox::information(this, "Check",
                                     "Kitchen conditions are satisfied.");
        } else {
            QMessageBox::warning(this, "Check",
                                 "Kitchen conditions are NOT satisfied.");
        }
    }

    void saveFile() {
        QString path = QFileDialog::getSaveFileName(
                this, "Save", "", "Text files (*.txt)");
        if (path.isEmpty()) {
            return;
        }
        try {
            shop.saveToFile(path.toStdString());
        } catch (const std::exception& error) {
            showError(error);
        }
    }

    void openFile() {
        QString path = QFileDialog::getOpenFileName(
                this, "Open", "", "Text files (*.txt)");
        if (path.isEmpty()) {
            return;
        }
        try {
            shop.loadFromFile(path.toStdString());
            refreshList();
        } catch (const std::exception& error) {
            showError(error);
        }
    }

    QPushButton* makeButton(const QString& title, QVBoxLayout* layout) {
        QPushButton* button = new QPushButton(title);
        layout->addWidget(button);
        return button;
    }

public:
    MainWindow() {
        setWindowTitle("Kitchen shop");

        searchEdit = new QLineEdit();
        searchEdit->setPlaceholderText("Search by name prefix...");
        kitchenList = new QListWidget();
        infoText = new QTextEdit();
        infoText->setReadOnly(true);

        QVBoxLayout* leftLayout = new QVBoxLayout();
        leftLayout->addWidget(searchEdit);
        leftLayout->addWidget(kitchenList);

        QVBoxLayout* buttons = new QVBoxLayout();
        QPushButton* addKitchenButton = makeButton("Add kitchen", buttons);
        QPushButton* removeKitchenButton =
                makeButton("Remove kitchen", buttons);
        QPushButton* clearButton = makeButton("Remove all", buttons);
        QPushButton* addCabinetButton = makeButton("Add cabinet", buttons);
        QPushButton* removeCabinetButton =
                makeButton("Remove cabinet", buttons);
        QPushButton* addApplianceButton =
                makeButton("Add appliance", buttons);
        QPushButton* removeApplianceButton =
                makeButton("Remove appliance", buttons);
        QPushButton* checkButton = makeButton("Check conditions", buttons);
        QPushButton* openButton = makeButton("Open file...", buttons);
        QPushButton* saveButton = makeButton("Save file...", buttons);
        buttons->addStretch();

        QHBoxLayout* mainLayout = new QHBoxLayout(this);
        mainLayout->addLayout(leftLayout, 1);
        mainLayout->addWidget(infoText, 2);
        mainLayout->addLayout(buttons);

        connect(searchEdit, &QLineEdit::textChanged, this,
                [this]() { refreshList(); });
        connect(kitchenList, &QListWidget::currentRowChanged, this,
                [this]() { showInfo(); });
        connect(addKitchenButton, &QPushButton::clicked, this,
                [this]() { addKitchen(); });
        connect(removeKitchenButton, &QPushButton::clicked, this,
                [this]() { removeKitchen(); });
        connect(clearButton, &QPushButton::clicked, this,
                [this]() { clearAll(); });
        connect(addCabinetButton, &QPushButton::clicked, this,
                [this]() { addCabinet(); });
        connect(removeCabinetButton, &QPushButton::clicked, this,
                [this]() { removeCabinet(); });
        connect(addApplianceButton, &QPushButton::clicked, this,
                [this]() { addAppliance(); });
        connect(removeApplianceButton, &QPushButton::clicked, this,
                [this]() { removeAppliance(); });
        connect(checkButton, &QPushButton::clicked, this,
                [this]() { checkKitchen(); });
        connect(openButton, &QPushButton::clicked, this,
                [this]() { openFile(); });
        connect(saveButton, &QPushButton::clicked, this,
                [this]() { saveFile(); });
    }
};

int runGui(int argc, char* argv[]) {
    QApplication app(argc, argv);
    MainWindow window;
    window.resize(900, 500);
    window.show();
    return app.exec();
}
