#include "PathSelectDialog.h"
#include "jrpg_style.h"
#include "Character.h"
#include <QVBoxLayout>
#include <QStringLiteral>

PathSelectDialog::PathSelectDialog(QWidget *parent) : QDialog(parent) {
    setWindowTitle(QStringLiteral("■ 选择魔王之道 ■"));
    setMinimumSize(780, 620); setStyleSheet(JRPG_STYLE);
    auto* lay = new QVBoxLayout(this); lay->setSpacing(16);

    auto* title = new QLabel(QStringLiteral("◆ 选 择 你 的 魔 王 之 道 ◆"));
    title->setStyleSheet("font-size:32px;font-weight:bold;color:#e0b060;font-family:'Courier New','SimSun',monospace;");
    title->setAlignment(Qt::AlignCenter); lay->addWidget(title);

    auto* sep = new QLabel(QStringLiteral("━━━━━━━━━━━━━━━━━━━━━━━━━━"));
    sep->setStyleSheet("color:#4870b0;font-size:25px;"); sep->setAlignment(Qt::AlignCenter); lay->addWidget(sep);

    auto* base = new QLabel(QStringLiteral("基础属性：HP 120 / MP 60 / 力量 18 / 敏捷 12 / 魔力 16"));
    base->setStyleSheet("font-size:25px;"); base->setAlignment(Qt::AlignCenter); lay->addWidget(base);

    m_pathCombo = new QComboBox();
    {QStringList items;QStringList ids={"destruction","shadow","contract","chaos","fallen"};for(int i=0;i<ids.size();i++){auto p=createPathById(ids[i]);if(p){items.append(QStringLiteral("【%1】%2 - %3").arg(i+1).arg(p->getTitle()).arg(p->getPassiveText().mid(3)));}}m_pathCombo->addItems(items);}
    lay->addWidget(m_pathCombo);

    m_pathInfo = new QLabel(); m_pathInfo->setWordWrap(true); m_pathInfo->setMinimumHeight(200);
    m_pathInfo->setStyleSheet("font-size:25px;background-color:#0c1420;padding:16px;border:2px solid #304878;");
    lay->addWidget(m_pathInfo);
    connect(m_pathCombo,QOverload<int>::of(&QComboBox::currentIndexChanged),this,&PathSelectDialog::onPathSelected);
    onPathSelected(0);

    m_confirmBtn=new QPushButton(QStringLiteral("▼ 确认选择 ▼"));
    m_confirmBtn->setStyleSheet("color:#e0b060;font-weight:bold;font-size:28px;min-height:48px;");
    connect(m_confirmBtn,&QPushButton::clicked,this,&QDialog::accept);
    lay->addWidget(m_confirmBtn);
}
void PathSelectDialog::onPathSelected(int index){
    m_selectedPath=index+1;
    QStringList ids={"destruction","shadow","contract","chaos","fallen"};
    if(index<0||index>=ids.size())return;
    auto p=createPathById(ids[index]);if(!p)return;
    m_pathInfo->setText(QStringLiteral("【%1】\n背景：%2\n%3\n特殊技：%4——%5").arg(p->getTitle()).arg(p->getLore()).arg(p->getPassiveText()).arg(p->getSkillName()).arg(p->getSkillDesc()));
}
