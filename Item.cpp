#include "Item.h"
#include "Character.h"  // 需要完整的Player定义
#include <QFile>
#include <QTextStream>
#include <QDebug>

void Consumable::use(Player& user) {
    if (m_healHp > 0) {
        user.heal(m_healHp);
        qDebug() << "使用了" << m_name << "，恢复了" << m_healHp << "点HP。";
    }
    if (m_healMp > 0) {
        user.restoreMp(m_healMp);
        qDebug() << "使用了" << m_name << "，恢复了" << m_healMp << "点MP。";
    }
}

QVector<std::shared_ptr<Item>> loadItemsFromConfig(const QString& path) {
    QVector<std::shared_ptr<Item>> result;
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "警告：未找到物品配置文件" << path;
        return result;
    }

    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine();
        if (line.isEmpty() || line.startsWith('#')) continue;

        QStringList parts = line.split('|');
        if (parts.size() < 4) continue;

        QString id = parts[0];
        QString type = parts[1];
        QString name = parts[2];
        QString desc = parts[3];

        if (type == "consumable" && parts.size() >= 7) {
            int hp = parts[4].toInt();
            int mp = parts[5].toInt();
            int p = parts[6].toInt();
            result.push_back(std::make_shared<Consumable>(id, name, desc, hp, mp, p));

        } else if (type == "equipment" && parts.size() >= 11) {
            QString slot = parts[4];
            StatBonus b;
            b.hp = parts[5].toInt();
            b.mp = parts[6].toInt();
            b.strength = parts[7].toInt();
            b.agility = parts[8].toInt();
            b.magic = parts[9].toInt();
            int p = parts[10].toInt();
            result.push_back(std::make_unique<Equipment>(id, name, desc, slot, b, p));
        }
    }
    qDebug() << "已加载" << result.size() << "个物品。";
    return result;
}
