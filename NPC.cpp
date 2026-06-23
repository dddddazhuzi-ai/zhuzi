#include "NPC.h"
#include <QFile>
#include <QTextStream>
#include <QDebug>

// ---------- 默认构造 ----------
NPC::NPC()
    : Character("Unknown", 80, 20, 12, 8, 8)
    , m_faction("Neutral")
    , m_affinity(0)
    , m_location("Unknown"){}

// ---------- 完整构造 ----------
NPC::NPC(const QString& name, const QString& faction, int affinity,
         const QString& location,
         int hp, int mp, int strength, int agility, int magic,
         const QVector<QString>& dialogs,
         const QVector<QString>& shop)
    : Character(name, hp, mp, strength, agility, magic)
    , m_faction(faction)
    , m_affinity(affinity)
    , m_location(location)
    , m_dialogueTexts(dialogs)
    , m_shopItems(shop)
{
}

// ---------- 对话 ----------
QString NPC::getDialogue(int index) const
{
    if (index < 0 || index >= m_dialogueTexts.size())
        return QStringLiteral("……");       // 无语
    return m_dialogueTexts[index];
}

QString NPC::talk() const
{
    if (m_affinity >= 50) {
        // 友好：认出魔王身份，愿意追随
        return m_name + QStringLiteral("：魔王大人，我愿再次追随您。");
    }
    if (m_affinity >= 0) {
        // 中立：观望态度
        return m_name + QStringLiteral("：我会观察你的选择。");
    }
    // 敌对：畏惧/排斥
    return m_name + QStringLiteral("：别靠近我，怪物。");
}

QString NPC::react(const QString& worldState) const
{
    if (worldState == "revenge")
        return m_name + QStringLiteral(" 对你的复仇感到敬畏。");
    if (worldState == "darkness")
        return m_name + QStringLiteral(" 因你的黑暗力量而恐惧。");
    if (worldState == "redemption")
        return m_name + QStringLiteral(" 似乎看见了另一种可能。");
    // 默认：谨慎观察
    return m_name + QStringLiteral(" 正谨慎地观察局势。");
}

// ---------- 配置文件加载 ----------
QVector<NPC> NPC::loadFromConfig(const QString& path)
{
    QVector<NPC> result;
    QFile file(path);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return result;

    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine();

        // 处理 Windows 换行符残留
        if (line.endsWith('\r'))
            line.chop(1);

        // 跳过空行和注释
        if (line.isEmpty() || line.startsWith('#'))
            continue;

        // 管道 '|' 分隔字段
        QStringList parts = line.split('|');
        if (parts.size() < 12) continue;   // 最少 12 字段

        // 解析基本字段
        QString name    = parts[0];
        QString faction = parts[1];
        int     affinity = parts[2].toInt();
        QString location = parts[3];
        int     hp  = parts[4].toInt();
        int     mp  = parts[5].toInt();
        int     str = parts[6].toInt();
        int     agi = parts[7].toInt();
        int     mag = parts[8].toInt();

        // 三段对话
        QVector<QString> dialogs = {
            parts[9], parts[10], parts[11]
        };

        // 可选：商品 ID 列表
        QVector<QString> shop;
        if (parts.size() >= 13 && !parts[12].isEmpty()) {
            for (auto& itemId : parts[12].split(',')) {
                QString trimmed = itemId.trimmed();
                if (!trimmed.isEmpty())
                    shop.push_back(trimmed);
            }
        }

        result.append(NPC(name, faction, affinity, location,
                          hp, mp, str, agi, mag, dialogs, shop));
    }

    return result;
}
