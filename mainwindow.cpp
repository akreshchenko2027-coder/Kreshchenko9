#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    lessonLines = {
        "hello world",
        "typing trainer example",
        "qt widgets keyboard practice"
    };

    setFocusPolicy(Qt::StrongFocus);

    keyboardButtons = ui->keyboardWidget->findChildren<QPushButton*>();

    updateText();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::keyPressEvent(QKeyEvent *event)
{
    QString text = event->text();

    if(event->key() == Qt::Key_Backspace)
    {
        if(charIndex > 0)
            charIndex--;

        updateText();
        return;
    }

    if(text.isEmpty())
        return;

    QString currentLine = lessonLines[lineIndex];

    if(charIndex >= currentLine.length())
        return;

    QChar expected = currentLine[charIndex];
    QChar typed = text[0];

    lastError = (typed != expected);

    charIndex++;

    highlightKey(text.toUpper());

    if(charIndex >= currentLine.length())
    {
        lineIndex++;
        charIndex = 0;

        if(lineIndex >= lessonLines.size())
            lineIndex = lessonLines.size()-1;
    }

    updateText();
}

void MainWindow::updateText()
{
    QString prevLine = "";
    QString currentLine = lessonLines[lineIndex];

    if(lineIndex > 0)
        prevLine = lessonLines[lineIndex-1];

    QString pre = currentLine.left(charIndex);
    QString cur = currentLine.mid(charIndex,1);
    QString post = currentLine.mid(charIndex+1);

    QString html;

    html += "<div style='color:gray'>" + prevLine.toHtmlEscaped() + "</div>";

    html += "<span style='background:#cfe8ff;'>" + pre.toHtmlEscaped() + "</span>";

    if(lastError)
        html += "<span style='background:#ff8080;'>" + cur.toHtmlEscaped() + "</span>";
    else
        html += "<span style='background:#ffe08a;'>" + cur.toHtmlEscaped() + "</span>";

    html += post.toHtmlEscaped();

    ui->textLabel->setText(html);
}

void MainWindow::highlightKey(QString key)
{
    if(activeKey)
        activeKey->setDown(false);

    for(auto b : keyboardButtons)
    {
        if(b->text().toUpper() == key)
        {
            b->setDown(true);
            activeKey = b;
            break;
        }
    }
}
