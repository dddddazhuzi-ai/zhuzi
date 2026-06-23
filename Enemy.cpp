#include "Enemy.h"
#include <QDebug>
#include <QRandomGenerator>

// ============================================================
// Enemy 类 — 方法实现
// ============================================================

// ---------- 默认构造 ----------
Enemy::Enemy()
    : Character("", 0, 0, 0, 0, 0)
    , m_enemyType(QStringLiteral("小怪"))
    , m_location("")
    , m_description("")
    , m_encountered(false)
    , m_expReward(0)
    , m_goldReward(0)
    , m_defending(false)
{
}

// ---------- 完整构造 ----------
Enemy::Enemy(const QString& name,
             int hp, int mp, int strength, int agility, int magic,
             const QString& type, const QString& location,
             const QString& description,
             int expReward, int goldReward)
    : Character(name, hp, mp, strength, agility, magic)
    , m_enemyType(type)
    , m_location(location)
    , m_description(description)
    , m_encountered(false)
    , m_expReward(expReward)
    , m_goldReward(goldReward)
    , m_defending(false)
{
}

// -------------------------------------------------------
//  AI 决策 — 按敌人类型分三档概率
// -------------------------------------------------------
EnemyAI Enemy::decideAction() const
{
    int roll = QRandomGenerator::global()->bounded(0, 100);

    if (m_enemyType == QStringLiteral("Boss")) {
        // Boss：不会逃跑，有特殊技
        if      (roll < 60) return EnemyAI::Attack;
        else if (roll < 80) return EnemyAI::Defend;
        else                return EnemyAI::Special;
    }
    else if (m_enemyType == QStringLiteral("精英")) {
        // 精英：会逃跑，无特殊技
        if      (roll < 60) return EnemyAI::Attack;
        else if (roll < 85) return EnemyAI::Defend;
        else                return EnemyAI::Flee;
    }
    else {
        // 小怪：逃跑概率最高
        if      (roll < 70) return EnemyAI::Attack;
        else if (roll < 85) return EnemyAI::Defend;
        else                return EnemyAI::Flee;
    }
}

// -------------------------------------------------------
//  配置文件加载
//  格式：名字|HP|MP|力量|敏捷|魔力|类型|场景|简介|EXP|金币
// -------------------------------------------------------
QVector<Enemy> Enemy::loadFromConfig(const QString& path)
{
    QVector<Enemy> result;
    QFile file(path);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "警告：未找到敌人配置文件" << path << "，使用空列表。";
        return result;
    }

    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine();
        if (line.isEmpty() || line.startsWith('#'))
            continue;

        QStringList parts = line.split('|');
        // 最少需要 11 个字段
        if (parts.size() < 11) continue;

        result.append(Enemy(
            parts[0],                     // 名字
            parts[1].toInt(),             // HP
            parts[2].toInt(),             // MP
            parts[3].toInt(),             // 力量
            parts[4].toInt(),             // 敏捷
            parts[5].toInt(),             // 魔力
            parts[6],                     // 类型
            parts[7],                     // 所在场景
            parts[8],                     // 简介
            parts[9].toInt(),             // EXP 奖励
            parts[10].toInt()             // 金币奖励
        ));
    }

    file.close();
    qDebug() << "已加载" << result.size() << "个敌人配置。";
    return result;
}
