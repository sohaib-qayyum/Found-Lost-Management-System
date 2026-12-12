#include "itemform.h"
#include "validation.h"

#include <QLineEdit>
#include <QComboBox>
#include <QTextEdit>
#include <QDateEdit>
#include <QLabel>
#include <QPushButton>
#include <QFrame>
#include <QFormLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QDate>

ItemForm::ItemForm(FormType type, QWidget *parent)
    : QWidget(parent)
    , formType(type)
{
    bool isLost = (formType == LostForm);

    // ---------- Heading ----------
    QLabel *titleLabel = new QLabel(isLost ? "Report Lost Item" : "Report Found Item");
    titleLabel->setObjectName("formTitle");

    QLabel *subtitleLabel = new QLabel(isLost
        ? "Fill in the details of the item you lost. Fields marked * are required."
        : "Fill in the details of the item you found. Fields marked * are required.");
    subtitleLabel->setObjectName("formSubtitle");

    // ---------- Input fields ----------
    nameEdit = new QLineEdit;
    nameEdit->setPlaceholderText("e.g. Black leather wallet");
    nameEdit->setMaxLength(50);

    categoryBox = new QComboBox;
    categoryBox->addItem("Select category...");          // index 0 = nothing chosen
    QStringList categories = { "Wallet", "Phone", "ID Card", "Keys", "Books / Notes",
                               "Bag", "Electronics", "Clothing", "Other" };
    categoryBox->addItems(categories);

    descriptionEdit = new QTextEdit;
    descriptionEdit->setPlaceholderText("Colour, brand, marks or anything that helps identify the item");
    descriptionEdit->setMinimumHeight(90);
    descriptionEdit->setMaximumHeight(120);

    locationEdit = new QLineEdit;
    locationEdit->setPlaceholderText(isLost ? "e.g. Library, second floor"
                                            : "e.g. Cafeteria, near the counter");
    locationEdit->setMaxLength(60);

    dateEdit = new QDateEdit(QDate::currentDate());
    dateEdit->setCalendarPopup(true);
    dateEdit->setMaximumDate(QDate::currentDate());      // future dates are not allowed
    dateEdit->setDisplayFormat("dd/MM/yyyy");

    contactEdit = new QLineEdit;
    contactEdit->setPlaceholderText("Phone (03001234567) or email");
    contactEdit->setMaxLength(50);

    // ---------- Error message area (hidden until needed) ----------
    errorLabel = new QLabel;
    errorLabel->setObjectName("errorLabel");
    errorLabel->setWordWrap(true);
    errorLabel->hide();

    // ---------- Buttons ----------
    submitButton = new QPushButton(isLost ? "Submit Lost Report" : "Submit Found Report");
    submitButton->setObjectName("submitButton");
    submitButton->setCursor(Qt::PointingHandCursor);

    clearButton = new QPushButton("Clear");
    clearButton->setObjectName("clearButton");
    clearButton->setCursor(Qt::PointingHandCursor);

    // ---------- Layout: label + field rows ----------
    QFormLayout *formLayout = new QFormLayout;
    formLayout->setVerticalSpacing(14);
    formLayout->addRow("Item Name *", nameEdit);
    formLayout->addRow("Category *", categoryBox);
    formLayout->addRow("Description *", descriptionEdit);
    formLayout->addRow(isLost ? "Where lost? *" : "Where found? *", locationEdit);
    formLayout->addRow(isLost ? "Date Lost *" : "Date Found *", dateEdit);
    formLayout->addRow("Your Contact *", contactEdit);

    QHBoxLayout *buttonLayout = new QHBoxLayout;
    buttonLayout->addStretch();
    buttonLayout->addWidget(clearButton);
    buttonLayout->addWidget(submitButton);

    // White card that holds the form
    QFrame *card = new QFrame;
    card->setObjectName("formCard");
    card->setMaximumWidth(700);
    QVBoxLayout *cardLayout = new QVBoxLayout(card);
    cardLayout->setContentsMargins(25, 25, 25, 25);
    cardLayout->setSpacing(16);
    cardLayout->addLayout(formLayout);
    cardLayout->addWidget(errorLabel);
    cardLayout->addLayout(buttonLayout);

    // Whole page
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(30, 30, 30, 30);
    mainLayout->setSpacing(10);
    mainLayout->addWidget(titleLabel);
    mainLayout->addWidget(subtitleLabel);
    mainLayout->addSpacing(10);
    mainLayout->addWidget(card, 0, Qt::AlignLeft);
    mainLayout->addStretch();

    // ---------- Colours (kept here so this file is self-contained) ----------
    setStyleSheet(R"(
        QLabel#formTitle    { color: #0B1F4B; font-size: 26px; font-weight: bold; }
        QLabel#formSubtitle { color: #44546F; font-size: 15px; }

        QFrame#formCard { background-color: white; border-radius: 12px; }
        QFrame#formCard QLabel { color: #0B1F4B; font-size: 14px; }
        QFrame#formCard QLabel#errorLabel {
            color: #B3261E;
            background-color: #FDECEA;
            border-radius: 6px;
            padding: 8px;
        }

        QFrame#formCard QLineEdit, QFrame#formCard QTextEdit,
        QFrame#formCard QComboBox, QFrame#formCard QDateEdit {
            background-color: white;
            color: #0B1F4B;
            border: 1px solid #B8C7E0;
            border-radius: 6px;
            padding: 6px;
            font-size: 14px;
        }
        QFrame#formCard QLineEdit:focus, QFrame#formCard QTextEdit:focus,
        QFrame#formCard QComboBox:focus, QFrame#formCard QDateEdit:focus {
            border: 2px solid #2F6FED;
        }
        QComboBox QAbstractItemView, QCalendarWidget QAbstractItemView {
            background-color: white;
            color: #0B1F4B;
            selection-background-color: #2F6FED;
            selection-color: white;
        }

        QPushButton#submitButton {
            background-color: #2F6FED; color: white; border: none;
            border-radius: 8px; padding: 10px 22px; font-size: 14px; font-weight: bold;
        }
        QPushButton#submitButton:hover { background-color: #1F57C7; }
        QPushButton#clearButton {
            background-color: #E3EAF6; color: #0B1F4B; border: none;
            border-radius: 8px; padding: 10px 22px; font-size: 14px;
        }
        QPushButton#clearButton:hover { background-color: #D0DBEE; }
    )");

    // ---------- Connect buttons to functions ----------
    connect(submitButton, &QPushButton::clicked, this, &ItemForm::submitForm);
    connect(clearButton,  &QPushButton::clicked, this, &ItemForm::clearForm);
}

// Checks every field. Returns an empty list if everything is fine.
QStringList ItemForm::findProblems() const
{
    QStringList problems;

    // Item name
    std::string name = cleanText(nameEdit->text().toStdString());
    if (name.empty())
        problems << "Item name is required.";
    else if (name.size() < 2)
        problems << "Item name must be at least 2 characters.";

    // Category (index 0 is the "Select category..." placeholder)
    if (categoryBox->currentIndex() == 0)
        problems << "Please select a category.";

    // Description
    std::string description = cleanText(descriptionEdit->toPlainText().toStdString());
    if (description.empty())
        problems << "Description is required.";
    else if (description.size() < 10)
        problems << "Description must be at least 10 characters.";
    else if (description.size() > 300)
        problems << "Description must be 300 characters or fewer.";

    // Location
    std::string location = cleanText(locationEdit->text().toStdString());
    if (location.empty())
        problems << "Location is required.";
    else if (location.size() < 3)
        problems << "Location must be at least 3 characters.";

    // Contact
    std::string contact = cleanText(contactEdit->text().toStdString());
    if (contact.empty())
        problems << "Contact is required.";
    else if (!isValidContact(contact))
        problems << "Contact must be a valid phone number (e.g. 0300-1234567) or email address.";

    return problems;
}

// Copies the (already checked) form values into an Item structure.
Item ItemForm::buildItem() const
{
    Item item;
    item.id          = 0;   // the real ID will be given when we save (Milestone 3)
    item.name        = cleanText(nameEdit->text().toStdString());
    item.category    = categoryBox->currentText().toStdString();
    item.description = cleanText(descriptionEdit->toPlainText().toStdString());
    item.location    = cleanText(locationEdit->text().toStdString());
    item.date        = dateEdit->date().toString("dd/MM/yyyy").toStdString();
    item.contact     = cleanText(contactEdit->text().toStdString());
    return item;
}

void ItemForm::submitForm()
{
    QStringList problems = findProblems();

    if (!problems.isEmpty())
    {
        errorLabel->setText("Please fix the following:\n- " + problems.join("\n- "));
        errorLabel->show();
        return;                         // stop here, nothing is submitted
    }

    errorLabel->hide();
    Item item = buildItem();

    // Milestone 3 will save 'item' to a file here.
    // For now we just show it, to prove the form collected the data correctly.
    QString kind = (formType == LostForm) ? "Lost" : "Found";
    QString summary =
        "Name: "        + QString::fromStdString(item.name)        + "\n"
        "Category: "    + QString::fromStdString(item.category)    + "\n"
        "Description: " + QString::fromStdString(item.description) + "\n"
        "Location: "    + QString::fromStdString(item.location)    + "\n"
        "Date: "        + QString::fromStdString(item.date)        + "\n"
        "Contact: "     + QString::fromStdString(item.contact)     + "\n\n"
        "(Saving to a file will be added in Milestone 3.)";

    QMessageBox::information(this, kind + " report is valid", summary);
    clearForm();
}

void ItemForm::clearForm()
{
    nameEdit->clear();
    categoryBox->setCurrentIndex(0);
    descriptionEdit->clear();
    locationEdit->clear();
    dateEdit->setDate(QDate::currentDate());
    contactEdit->clear();
    errorLabel->hide();
    nameEdit->setFocus();
}
