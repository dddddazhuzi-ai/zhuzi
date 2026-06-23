#ifndef PLAYER_H
#define PLAYER_H

#include "Character.h"       // 基类 Character
#include "IMaouPath.h"       // 职业接口
#include "Item.h"            // Equipment 类, StatBonus
#include "Inventory.h"       // 背包
#include <memory>

// ============================================================
// Player — 玩家角色（转世魔王）
// 职责：经验/升级、金币、职业路径、装备、物品使用
// ============================================================
class Player : public Character {
public:
    // ---------- 构造 ----------
    // 初始属性：HP 120 / MP 60 / 力量 18 / 敏捷 12 / 魔力 16 / 金币 100
    explicit Player(const QString& name);

    // ---------- 职业路径 ----------
    // 选择魔王之道（绑定职业 + 叠加被动加成）
    void choosePath(std::unique_ptr<IMaouPath> path);

    // 发动职业技能
    ActionResult specialAction(Character& target);

    // 查询职业信息
    QString    getTitle()  const;
    QString    getPathId() const;            // destruction / shadow / ...
    IMaouPath* getPath()   const { return m_path.get(); }

    // ---------- 经验 & 升级 ----------
    // 添加经验，达到阈值自动升级（支持连升多级）
    QString addExp(int amount);

    int getExp()      const { return m_exp; }
    int getExpToNext() const { return m_level * 100; }
    void setExp(int exp)    { m_exp = exp; }

    // ---------- 金币 ----------
    int  getGold() const { return m_gold; }
    void setGold(int gold) { m_gold = gold; }
    void addGold(int amount) {
        m_gold += amount;
        if (m_gold < 0) m_gold = 0;
    }

    // ---------- 背包 & 物品 ----------
    Inventory& getInventory() { return m_inventory; }
    void       addItem(Item* item) { m_inventory.add(item); }

    // 使用消耗品（回血/回蓝）
    bool useItem(const QString& name);

    // ---------- 装备系统 ----------
    // 穿上装备（自动卸下旧装备并扣减旧加成）
    bool equipItem(Equipment* eq);

    // 卸下指定槽位装备
    bool unequipItem(const QString& slot);   // "武器" / "防具" / "饰品"

    // 检查某物品是否已装备
    bool isEquipped(const QString& name) const;

    // 查询三槽装备
    Equipment* getWeapon()    const { return m_weaponSlot;    }
    Equipment* getArmor()     const { return m_armorSlot;     }
    Equipment* getAccessory() const { return m_accessorySlot; }

    // ---------- 回合（当前无操作） ----------
    void onTurn() override {}

private:
    int  m_exp  = 0;              // 当前累计经验值
    int  m_gold = 100;            // 金币

    std::unique_ptr<IMaouPath> m_path;          // 当前职业路径
    Inventory                  m_inventory;      // 背包
    Equipment* m_weaponSlot    = nullptr;        // 武器槽
    Equipment* m_armorSlot     = nullptr;        // 防具槽
    Equipment* m_accessorySlot = nullptr;        // 饰品槽
};

#endif // PLAYER_H
