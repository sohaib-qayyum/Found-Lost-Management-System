#include "browsepage.h"
#include "search.h"
#include "editdialog.h"

#include <QComboBox>
#include <QLineEdit>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QHeaderView>
#include <QLabel>
#include <QFrame>
#include <QPushButton>
#include <QMessageBox>
#include <QVBoxLayout>
#include <QHBoxLayout>

BrowsePage::BrowsePage(QWidget *parent)
    : QWidget(parent)
{
    // ---------- Heading ----------
    QLabel *titleLabel = new QLabel("Browse Items");
    titleLabel->setObjectName("pageTitle");

    QLabel *subtitleLabel = new QLabel("Choose Lost or Found, search by name or category, and select a row to see everything about it.");
    subtitleLabel->setObjectName("pageSubtitle");
    subtitleLabel->setWordWrap(true);

    // ---------- Top row: type drop-down + search box ----------
    typeBox = new QComboBox;
    typeBox->addItem("Lost Items");     // index 0
    typeBox->addItem("Found Items");    // index 1
    typeBox->setMinimumWidth(150);

    searchEdit = new QLineEdit;
    searchEdit->setPlaceholderText("Search by item name or category...");
    searchEdit->setClearButtonEnabled(true);

    QHBoxLayout *topRow = new QHBoxLayout;
    topRow->addWidget(typeBox);
    topRow->addWidget(searchEdit, 1);

    // ---------- Table ----------
    table = new QTableWidget(0, 5);
    table->setHorizontalHeaderLabels({ "ID", "Item Name", "Category", "Location", "Date" });
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);      // user cannot type in cells
    table->setSelectionBehavior(QAbstractItemView::SelectRows);     // click selects the whole row
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setAlternatingRowColors(true);
    table->setShowGrid(false);
    table->verticalHeader()->hide();
    table->verticalHeader()->setDefaultSectionSize(36);               // row height
    table->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);

    countLabel = new QLabel;
    countLabel->setObjectName("countLabel");

    editButton = new QPushButton("Edit Selected");
    editButton->setObjectName("editButton");
    editButton->setCursor(Qt::PointingHandCursor);
    editButton->setEnabled(false);          // only usable when a row is selected

    QHBoxLayout *bottomRow = new QHBoxLayout;
    bottomRow->addWidget(countLabel, 1);
    bottomRow->addWidget(editButton);

    // ---------- Details panel ----------
    detailsTitle = new QLabel("No record selected");
    detailsTitle->setObjectName("detailsTitle");
    detailsTitle->setTextFormat(Qt::PlainText);

    detailsBody = new QLabel("Click a row in the table to see the full details here.");
    detailsBody->setObjectName("detailsBody");
    detailsBody->setTextFormat(Qt::PlainText);   // show text exactly as typed
    detailsBody->setWordWrap(true);
    detailsBody->setAlignment(Qt::AlignLeft | Qt::AlignTop);

    QFrame *detailsCard = new QFrame;
    detailsCard->setObjectName("detailsCard");
    detailsCard->setMinimumHeight(160);
    QVBoxLayout *detailsLayout = new QVBoxLayout(detailsCard);
    detailsLayout->setContentsMargins(20, 15, 20, 15);
    detailsLayout->addWidget(detailsTitle);
    detailsLayout->addWidget(detailsBody, 1);

    // ---------- Whole page ----------
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(30, 30, 30, 30);
    mainLayout->setSpacing(10);
    mainLayout->addWidget(titleLabel);
    mainLayout->addWidget(subtitleLabel);
    mainLayout->addSpacing(6);
    mainLayout->addLayout(topRow);
    mainLayout->addWidget(table, 1);
    mainLayout->addLayout(bottomRow);
    mainLayout->addWidget(detailsCard);

    // ---------- Colours ----------
    setStyleSheet(R"(
        QLabel#pageTitle    { color: #0B1F4B; font-size: 26px; font-weight: bold; }
        QLabel#pageSubtitle { color: #44546F; font-size: 15px; }
        QLabel#countLabel   { color: #44546F; font-size: 13px; }

        QLineEdit, QComboBox {
            background-color: white; color: #0B1F4B;
            border: 1px solid #B8C7E0; border-radius: 6px;
            padding: 8px; font-size: 14px;
        }
        QLineEdit:focus, QComboBox:focus { border: 2px solid #2F6FED; }
        QComboBox QAbstractItemView {
            background-color: white; color: #0B1F4B;
            selection-background-color: #2F6FED; selection-color: white;
        }

        QTableWidget {
            background-color: white; alternate-background-color: #F3F7FD;
            color: #0B1F4B; border: 1px solid #D5E0F2; border-radius: 8px;
            font-size: 14px;
        }
        QTableWidget::item:selected { background-color: #2F6FED; color: white; }
        QHeaderView::section {
            background-color: #0B1F4B; color: white;
            padding: 8px; padding-left: 8px; border: none; font-weight: bold;
        }

        QPushButton#editButton {
            background-color: #2F6FED; color: white; border: none;
            border-radius: 8px; padding: 8px 20px; font-size: 14px; font-weight: bold;
        }
        QPushButton#editButton:hover { background-color: #1F57C7; }
        QPushButton#editButton:disabled { background-color: #B8C7E0; color: #EEF4FB; }

        QFrame#detailsCard { background-color: white; border-radius: 12px; }
        QLabel#detailsTitle { color: #0B1F4B; font-size: 17px; font-weight: bold; }
        QLabel#detailsBody  { color: #263A5E; font-size: 14px; }
    )");

    // ---------- Connections ----------
    // Switching Lost/Found reloads from the other file
    connect(typeBox, &QComboBox::currentIndexChanged, this, &BrowsePage::refresh);
    // Typing in the search box filters the table immediately
    connect(searchEdit, &QLineEdit::textChanged, this, &BrowsePage::applyFilter);
    // Selecting a row shows its details
    connect(table, &QTableWidget::itemSelectionChanged, this, &BrowsePage::showSelectedDetails);
    // Edit button, or double-clicking a row, opens the Edit window
    connect(editButton, &QPushButton::clicked, this, &BrowsePage::editSelected);
    connect(table, &QTableWidget::cellDoubleClicked, this, &BrowsePage::editSelected);

    refresh();
}

ItemType BrowsePage::currentType() const
{
    if (typeBox->currentIndex() == 0)
        return LostItems;
    else
        return FoundItems;
}

void BrowsePage::refresh()
{
    allItems = loadItems(currentType());   // read the file again
    applyFilter();
}

void BrowsePage::applyFilter()
{
    std::vector<Item> matches = searchItems(allItems, searchEdit->text().toStdString());

    // Newest records first: walk through the matches from the end to the start
    shownItems.clear();
    for (int i = (int)matches.size() - 1; i >= 0; i--)
        shownItems.push_back(matches[i]);

    // Fill the table
    table->setRowCount(0);                          // remove old rows
    table->setRowCount((int)shownItems.size());
    for (int row = 0; row < (int)shownItems.size(); row++)
    {
        const Item &item = shownItems[row];
        table->setItem(row, 0, new QTableWidgetItem(QString::number(item.id)));
        table->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(item.name)));
        table->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(item.category)));
        table->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(item.location)));
        table->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(item.date)));
    }

    // Message under the table
    QString kind = (currentType() == LostItems) ? "lost" : "found";
    if (allItems.empty())
        countLabel->setText("No " + kind + " items have been reported yet.");
    else if (shownItems.empty())
        countLabel->setText("No records match your search.");
    else
        countLabel->setText("Showing " + QString::number(shownItems.size()) + " of "
                            + QString::number(allItems.size()) + " " + kind + " records");

    showSelectedDetails();      // clears the details panel if nothing is selected
}

void BrowsePage::showSelectedDetails()
{
    QList<QTableWidgetItem *> selected = table->selectedItems();
    if (selected.isEmpty())
    {
        detailsTitle->setText("No record selected");
        detailsBody->setText("Click a row in the table to see the full details here.");
        editButton->setEnabled(false);
        return;
    }

    int row = selected.first()->row();
    if (row < 0 || row >= (int)shownItems.size())
    {
        editButton->setEnabled(false);
        return;
    }
    editButton->setEnabled(true);

    const Item &item = shownItems[row];
    detailsTitle->setText("Item #" + QString::number(item.id) + " - "
                          + QString::fromStdString(item.name));
    detailsBody->setText(
        "Category: "    + QString::fromStdString(item.category)    + "\n"
        "Description: " + QString::fromStdString(item.description) + "\n"
        "Location: "    + QString::fromStdString(item.location)    + "\n"
        "Date: "        + QString::fromStdString(item.date)        + "\n"
        "Contact: "     + QString::fromStdString(item.contact));
}

void BrowsePage::editSelected()
{
    QList<QTableWidgetItem *> selected = table->selectedItems();
    if (selected.isEmpty())
        return;

    int row = selected.first()->row();
    if (row < 0 || row >= (int)shownItems.size())
        return;

    // Open the Edit window with the current values filled in
    EditDialog dialog(shownItems[row], this);
    if (dialog.exec() != QDialog::Accepted)
        return;                                 // user pressed Cancel

    Item updated = dialog.updatedItem();
    if (!updateItem(currentType(), updated))
    {
        QMessageBox::critical(this, "Could not update",
            "The record could not be updated. It may have been removed, "
            "or the file could not be written.");
        refresh();
        return;
    }

    refresh();                                  // reload the table from the file

    // Select the edited record again (if it still matches the search)
    for (int i = 0; i < (int)shownItems.size(); i++)
    {
        if (shownItems[i].id == updated.id)
        {
            table->selectRow(i);
            break;
        }
    }

    QMessageBox::information(this, "Record updated",
        "Item #" + QString::number(updated.id) + " was updated and saved.");
}
