#ifndef CHARACTER_H
#define CHARACTER_H

#include <QString>
#include <QRandomGenerator>
#include <QVector>
#include <memory>
#include "ActionResult.h"
#include "Item.h"            // StatBonus
#include "Inventory.h"

// ============================================================
// Character — 所有战斗角色的基类
// 职责：属性管理、攻防基础、生命值操作
// ============================================================
class Character {
public:
    // ---------- 构造 / 析构 ----------
    Character(const QString& name, int hp, int mp,
              int strength, int agility, int magic);
    virtual ~Character() = default;

    // ---------- 战斗动作 ----------
    // 普通攻击：力量 + 等级×2
    virtual int  attack(Character& target);
    virtual void defend();

    // 回合行为 — 纯虚，派生类各自实现（或空实现）
    virtual void onTurn() = 0;

    // ---------- 生命值 / 法力值 ----------
    void takeDamage(int amount);
    void heal(int amount);
    void restoreMp(int amount);
    void healFull();                        // 满血满蓝
    bool isAlive() const;

    // ---------- 属性加成（装备/职业被动） ----------
    void addBonus(const StatBonus& bonus);

    // ---------- Getter ----------
    QString getName()     const { return m_name;     }
    int     getHp()       const { return m_hp;       }
    int     getMaxHp()    const { return m_maxHp;    }
    int     getMp()       const { return m_mp;       }
    int     getMaxMp()    const { return m_maxMp;    }
    int     getStrength() const { return m_strength; }
    int     getAgility()  const { return m_agility;  }
    int     getMagic()    const { return m_magic;    }
    int     getLevel()    const { return m_level;    }

    // ---------- Setter（带边界保护） ----------
    void setHp(int hp)    { m_hp    = qBound(0, hp, m_maxHp); }
    void setMp(int mp)    { m_mp    = qBound(0, mp, m_maxMp); }
    void setLevel(int lv) { m_level = lv;                      }
    void setName(const QString& name) { m_name = name;         }

protected:
    QString m_name;
    int     m_hp,      m_maxHp;       // 生命值 / 生命上限
    int     m_mp,      m_maxMp;       // 法力值 / 法力上限
    int     m_strength, m_agility, m_magic;  // 力量 / 敏捷 / 魔力
    int     m_level;                   // 等级（默认 = 1）
};

// ============================================================
// 向后兼容：以下 include 合并所有子类头文件
// 已有代码 #include "Character.h" 无需修改
// ============================================================
#include "IMaouPath.h"
#include "Player.h"
#include "NPC.h"
#include "Path.h"

#endif // CHARACTER_H
