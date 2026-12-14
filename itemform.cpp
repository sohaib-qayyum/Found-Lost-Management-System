#include "itemform.h"
#include "validation.h"
#include "storage.h"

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
#include <QDir>
#include <QScrollArea>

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
    std::vector<std::string> categories = getCategories();
    for (size_t i = 0; i < categories.size(); i++)
        categoryBox->addItem(QString::fromStdString(categories[i]));

    descriptionEdit = new QTextEdit;
    descriptionEdit->setPlaceholderText("Colour, brand, special marks...");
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

    // Whole page. Everything sits inside a scroll area, so on a small screen
    // the user can scroll down to the buttons instead of them being cut off.
    QWidget *content = new QWidget;
    content->setObjectName("formContent");
    QVBoxLayout *mainLayout = new QVBoxLayout(content);
    mainLayout->setContentsMargins(30, 30, 30, 30);
    mainLayout->setSpacing(10);
    mainLayout->addWidget(titleLabel);
    mainLayout->addWidget(subtitleLabel);
    mainLayout->addSpacing(10);
    mainLayout->addWidget(card, 0, Qt::AlignLeft);
    mainLayout->addStretch();

    QScrollArea *scroll = new QScrollArea;
    scroll->setObjectName("formScroll");
    scroll->viewport()->setObjectName("formViewport");
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setWidget(content);

    QVBoxLayout *outerLayout = new QVBoxLayout(this);
    outerLayout->setContentsMargins(0, 0, 0, 0);
    outerLayout->addWidget(scroll);

    // ---------- Colours (kept here so this file is self-contained) ----------
    setStyleSheet(R"(
        QScrollArea#formScroll { background-color: #EEF4FB; border: none; }
        QWidget#formViewport, QWidget#formContent { background-color: #EEF4FB; }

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
    // The rules are in validation.cpp (shared with the Edit window)
    std::vector<std::string> list = findItemProblems(
        cleanText(nameEdit->text().toStdString()),
        categoryBox->currentIndex() != 0,       // index 0 is "Select category..."
        cleanText(descriptionEdit->toPlainText().toStdString()),
        cleanText(locationEdit->text().toStdString()),
        cleanText(contactEdit->text().toStdString()));

    QStringList problems;
    for (size_t i = 0; i < list.size(); i++)
        problems << QString::fromStdString(list[i]);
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
    item.photoPath   = "";   // no photo yet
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

    // Save the record to lost_items.txt or found_items.txt
    ItemType type = (formType == LostForm) ? LostItems : FoundItems;
    if (!addItem(type, item))
    {
        QMessageBox::critical(this, "Could not save",
            "The report could not be saved to the file.\n"
            "Please check that the folder is not read-only and try again.");
        return;                         // keep the form filled so nothing is lost
    }

    QString kind = (formType == LostForm) ? "Lost" : "Found";
    QString fileName = (formType == LostForm) ? "lost_items.txt" : "found_items.txt";
    QString summary =
        "Your " + kind.toLower() + " item report was saved.\n\n"
        "Reference ID: " + QString::number(item.id) + "\n"
        "Name: "        + QString::fromStdString(item.name)        + "\n"
        "Category: "    + QString::fromStdString(item.category)    + "\n"
        "Location: "    + QString::fromStdString(item.location)    + "\n"
        "Date: "        + QString::fromStdString(item.date)        + "\n\n"
        "Saved in: " + QDir::current().absoluteFilePath(fileName);

    QMessageBox::information(this, kind + " report saved", summary);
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

bool ItemForm::hasUnsavedData() const
{
    return !nameEdit->text().trimmed().isEmpty()
        || categoryBox->currentIndex() != 0
        || !descriptionEdit->toPlainText().trimmed().isEmpty()
        || !locationEdit->text().trimmed().isEmpty()
        || !contactEdit->text().trimmed().isEmpty();
}
