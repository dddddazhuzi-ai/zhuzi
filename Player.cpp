#include "Player.h"


// ---------- 构造 ----------
Player::Player(const QString& name)
    : Character(name, 120, 60, 18, 12, 16)
    //      初始属性: HP 120 / MP 60 / 力量 18 / 敏捷 12 / 魔力 16
    , m_exp(0)
    , m_gold(100)
    , m_path(nullptr){}

// 职业路径

void Player::choosePath(std::unique_ptr<IMaouPath> path)
{
    m_path = std::move(path);
    // 立即叠加职业被动属性加成
    addBonus(m_path->passiveBonus());
}

ActionResult Player::specialAction(Character& target)
{
    if (!m_path) {
        return { false, QStringLiteral("你尚未选择魔王之道。") };
    }
    return m_path->execute(*this, target);
}

QString Player::getTitle() const
{
    return m_path ? m_path->getTitle()
                  : QStringLiteral("失落魔王");
}

QString Player::getPathId() const
{
    return m_path ? m_path->getId() : "none";
}

// ============================================================
// 经验 & 升级
// ============================================================

QString Player::addExp(int amount)
{
    int oldLevel = m_level;
    m_exp += amount;
    QString msg;

    // 支持连续升级（while 不是 if）
    while (m_exp >= getExpToNext()) {
        m_exp -= getExpToNext();        // 扣除当前等级所需经验
        m_level++;

        // 升级属性增益
        m_maxHp    += 10;
        m_maxMp    += 5;
        m_strength += 2;
        m_agility  += 1;
        m_magic    += 2;

        // 升级时满血满蓝
        m_hp = m_maxHp;
        m_mp = m_maxMp;

        msg += QStringLiteral(
            "=== 等级提升！Lv.%1 ===\n"
            "HP上限+10 MP上限+5 力量+2 敏捷+1 魔力+2\n\n")
            .arg(m_level);
    }

    // 兜底：如果升级了但 msg 为空（理论上不会发生）
    if (m_level > oldLevel && msg.isEmpty()) {
        msg = QStringLiteral("=== 等级提升！Lv.%1 ===\n").arg(m_level);
    }

    return msg;
}

// ============================================================
// 物品使用
// ============================================================

bool Player::useItem(const QString& name)
{
    Item* item = m_inventory.find(name);
    if (!item) return false;

    // 只能使用消耗品
    if (item->getType() != "consumable") return false;

    item->use(*this);            // 执行回血/回蓝效果
    m_inventory.remove(name);    // 消耗后移除
    return true;
}

// ============================================================
// 装备系统
// ============================================================

// 辅助函数：按槽位名返回对应装备指针的引用
static Equipment*& slotRef(Equipment*& weapon, Equipment*& armor,
                           Equipment*& accessory, const QString& slot)
{
    if (slot == QStringLiteral("武器"))  return weapon;
    if (slot == QStringLiteral("防具"))  return armor;
    return accessory;  // 默认：饰品
}

bool Player::equipItem(Equipment* eq)
{
    if (!eq) return false;

    QString slot = eq->getSlot();
    Equipment*& targetSlot = slotRef(m_weaponSlot, m_armorSlot,
                                     m_accessorySlot, slot);

    // 先卸下旧装备（扣减旧加成）
    if (targetSlot) {
        StatBonus old = targetSlot->getBonus();
        addBonus({ -old.hp, -old.mp, -old.strength,
                   -old.agility, -old.magic });
    }

    // 穿上新装备（叠加新加成）
    targetSlot = eq;
    addBonus(eq->getBonus());
    return true;
}

bool Player::unequipItem(const QString& slot)
{
    Equipment*& targetSlot = slotRef(m_weaponSlot, m_armorSlot,
                                     m_accessorySlot, slot);
    if (!targetSlot) return false;

    // 扣减旧加成
    StatBonus old = targetSlot->getBonus();
    addBonus({ -old.hp, -old.mp, -old.strength,
               -old.agility, -old.magic });

    targetSlot = nullptr;
    return true;
}

bool Player::isEquipped(const QString& name) const
{
    return (m_weaponSlot    && m_weaponSlot->getName()    == name)
        || (m_armorSlot     && m_armorSlot->getName()     == name)
        || (m_accessorySlot && m_accessorySlot->getName() == name);
}
