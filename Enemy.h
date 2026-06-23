#ifndef ENEMY_H
#define ENEMY_H

#include "Character.h"
#include <QVector>
#include <QFile>
#include <QIODevice>
#include <QTextStream>

// ============================================================
// 敌人 AI 行为模式
// ============================================================
enum class EnemyAI {
    Attack,     // 普通攻击
    Defend,     // 防御（减少下次所受伤害）
    Flee,       // 逃跑（战斗结束，无奖励）
    Special     // 特殊技（仅 Boss 类型使用）
};

// ============================================================
// Enemy — 敌人角色
// 职责：AI 决策、经验/金币奖励、配置文件加载
// ============================================================
class Enemy : public Character {
public:
    // ---------- 构造 ----------
    Enemy();

    // @param type        小怪 / 精英 / Boss
    // @param location   所在场景 ID
    // @param description  战斗面板展示的敌人简介
    // @param expReward  击败奖励经验
    // @param goldReward 击败奖励金币
    Enemy(const QString& name,
          int hp, int mp, int strength, int agility, int magic,
          const QString& type, const QString& location,
          const QString& description,
          int expReward = 0, int goldReward = 0);

    // ---------- 回合（无主动操作，由 GameWorld 驱动） ----------
    void onTurn() override {}

    // ---------- AI 决策 ----------
    // 根据敌人类型按概率返回行为：
    //   Boss:  攻击60% / 防御20% / 特殊20%
    //   精英:  攻击60% / 防御25% / 逃跑15%
    //   小怪:  攻击70% / 防御15% / 逃跑15%
    EnemyAI decideAction() const;

    // ---------- Getter ----------
    QString getEnemyType()     const { return m_enemyType;   }
    QString getLocation()      const { return m_location;    }
    QString getDescription()   const { return m_description; }
    int     getExpReward()     const { return m_expReward;   }
    int     getGoldReward()    const { return m_goldReward;  }
    bool    hasBeenEncountered() const { return m_encountered; }
    bool    isDefending()      const { return m_defending;   }

    // ---------- Setter ----------
    void markEncountered()      { m_encountered = true; }
    void setDefending(bool def) { m_defending = def;    }

    // ---------- 静态工厂 ----------
    // 格式：名字|HP|MP|力|敏|魔|类型|场景|简介|EXP|金币
    static QVector<Enemy> loadFromConfig(const QString& path);

private:
    QString m_enemyType;        // 小怪 / 精英 / Boss
    QString m_location;          // 所在场景
    QString m_description;       // 简介描述
    bool    m_encountered = false;  // 已被击败标记
    int     m_expReward   = 0;      // 经验奖励
    int     m_goldReward  = 0;      // 金币奖励
    bool    m_defending   = false;  // 是否处于防御状态
};

#endif // ENEMY_H
