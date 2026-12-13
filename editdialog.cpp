#include "editdialog.h"
#include "validation.h"

#include <QLineEdit>
#include <QComboBox>
#include <QTextEdit>
#include <QDateEdit>
#include <QLabel>
#include <QPushButton>
#include <QFormLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QDate>

EditDialog::EditDialog(const Item &item, QWidget *parent)
    : QDialog(parent)
    , originalItem(item)
{
    setObjectName("editDialog");
    setWindowTitle("Edit Item #" + QString::number(item.id));
    setMinimumWidth(520);

    QLabel *titleLabel = new QLabel("Edit Item #" + QString::number(item.id));
    titleLabel->setObjectName("dialogTitle");

    // ---------- Fields, filled with the current values ----------
    nameEdit = new QLineEdit(QString::fromStdString(item.name));
    nameEdit->setMaxLength(50);

    categoryBox = new QComboBox;
    std::vector<std::string> categories = getCategories();
    for (size_t i = 0; i < categories.size(); i++)
        categoryBox->addItem(QString::fromStdString(categories[i]));

    // Select the current category (add it if it is not in our list)
    QString currentCategory = QString::fromStdString(item.category);
    int index = categoryBox->findText(currentCategory);
    if (index < 0)
    {
        categoryBox->addItem(currentCategory);
        index = categoryBox->count() - 1;
    }
    categoryBox->setCurrentIndex(index);

    descriptionEdit = new QTextEdit;
    descriptionEdit->setPlainText(QString::fromStdString(item.description));
    descriptionEdit->setMinimumHeight(90);
    descriptionEdit->setMaximumHeight(120);

    locationEdit = new QLineEdit(QString::fromStdString(item.location));
    locationEdit->setMaxLength(60);

    QDate savedDate = QDate::fromString(QString::fromStdString(item.date), "dd/MM/yyyy");
    if (!savedDate.isValid())
        savedDate = QDate::currentDate();
    dateEdit = new QDateEdit(savedDate);
    dateEdit->setCalendarPopup(true);
    dateEdit->setMaximumDate(QDate::currentDate());
    dateEdit->setDisplayFormat("dd/MM/yyyy");

    contactEdit = new QLineEdit(QString::fromStdString(item.contact));
    contactEdit->setMaxLength(50);

    errorLabel = new QLabel;
    errorLabel->setObjectName("errorLabel");
    errorLabel->setWordWrap(true);
    errorLabel->hide();

    saveButton = new QPushButton("Save Changes");
    saveButton->setObjectName("saveButton");
    saveButton->setDefault(true);
    saveButton->setCursor(Qt::PointingHandCursor);

    cancelButton = new QPushButton("Cancel");
    cancelButton->setObjectName("cancelButton");
    cancelButton->setCursor(Qt::PointingHandCursor);

    // ---------- Layout ----------
    QFormLayout *formLayout = new QFormLayout;
    formLayout->setVerticalSpacing(12);
    formLayout->addRow("Item Name *", nameEdit);
    formLayout->addRow("Category *", categoryBox);
    formLayout->addRow("Description *", descriptionEdit);
    formLayout->addRow("Location *", locationEdit);
    formLayout->addRow("Date *", dateEdit);
    formLayout->addRow("Contact *", contactEdit);

    QHBoxLayout *buttonLayout = new QHBoxLayout;
    buttonLayout->addStretch();
    buttonLayout->addWidget(cancelButton);
    buttonLayout->addWidget(saveButton);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(25, 20, 25, 20);
    mainLayout->setSpacing(14);
    mainLayout->addWidget(titleLabel);
    mainLayout->addLayout(formLayout);
    mainLayout->addWidget(errorLabel);
    mainLayout->addLayout(buttonLayout);

    // ---------- Colours ----------
    setStyleSheet(R"(
        QDialog#editDialog { background-color: #EEF4FB; }
        QLabel { color: #0B1F4B; font-size: 14px; }
        QLabel#dialogTitle { font-size: 20px; font-weight: bold; }
        QLabel#errorLabel {
            color: #B3261E; background-color: #FDECEA;
            border-radius: 6px; padding: 8px;
        }
        QLineEdit, QTextEdit, QComboBox, QDateEdit {
            background-color: white; color: #0B1F4B;
            border: 1px solid #B8C7E0; border-radius: 6px;
            padding: 6px; font-size: 14px;
        }
        QLineEdit:focus, QTextEdit:focus, QComboBox:focus, QDateEdit:focus {
            border: 2px solid #2F6FED;
        }
        QComboBox QAbstractItemView, QCalendarWidget QAbstractItemView {
            background-color: white; color: #0B1F4B;
            selection-background-color: #2F6FED; selection-color: white;
        }
        QPushButton#saveButton {
            background-color: #2F6FED; color: white; border: none;
            border-radius: 8px; padding: 10px 22px; font-size: 14px; font-weight: bold;
        }
        QPushButton#saveButton:hover { background-color: #1F57C7; }
        QPushButton#cancelButton {
            background-color: #E3EAF6; color: #0B1F4B; border: none;
            border-radius: 8px; padding: 10px 22px; font-size: 14px;
        }
        QPushButton#cancelButton:hover { background-color: #D0DBEE; }
    )");

    connect(saveButton,   &QPushButton::clicked, this, &EditDialog::trySave);
    connect(cancelButton, &QPushButton::clicked, this, &QDialog::reject);
}

void EditDialog::trySave()
{
    // Same rules as the report forms (the shared function is in validation.cpp)
    std::vector<std::string> problems = findItemProblems(
        cleanText(nameEdit->text().toStdString()),
        true,                                   // a category is always selected here
        cleanText(descriptionEdit->toPlainText().toStdString()),
        cleanText(locationEdit->text().toStdString()),
        cleanText(contactEdit->text().toStdString()));

    if (!problems.empty())
    {
        QString message = "Please fix the following:";
        for (size_t i = 0; i < problems.size(); i++)
            message += "\n- " + QString::fromStdString(problems[i]);
        errorLabel->setText(message);
        errorLabel->show();
        return;                                 // stay open
    }

    accept();                                   // closes the window with "Accepted"
}

Item EditDialog::updatedItem() const
{
    Item item;
    item.id          = originalItem.id;           // the ID never changes
    item.name        = cleanText(nameEdit->text().toStdString());
    item.category    = categoryBox->currentText().toStdString();
    item.description = cleanText(descriptionEdit->toPlainText().toStdString());
    item.location    = cleanText(locationEdit->text().toStdString());
    item.date        = dateEdit->date().toString("dd/MM/yyyy").toStdString();
    item.contact     = cleanText(contactEdit->text().toStdString());
    item.photoPath   = originalItem.photoPath;    // photo stays as it was
    return item;
}
