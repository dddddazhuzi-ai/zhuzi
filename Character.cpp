#include "Character.h"

// ---------- 构造 ----------
Character::Character(const QString& name, int hp, int mp,
                     int strength, int agility, int magic)
    : m_name(name)
    , m_hp(hp),       m_maxHp(hp)
    , m_mp(mp),       m_maxMp(mp)
    , m_strength(strength)
    , m_agility(agility)
    , m_magic(magic)
    , m_level(1){}

// ---------- 普通攻击 ----------
int Character::attack(Character& target)
{
    int damage = m_strength + m_level * 2;
    target.takeDamage(damage);
    return damage;
}

// ---------- 防御（预留扩展） ----------
void Character::defend()
{
    // 当前为占位 — 具体防御逻辑在 GameWorld 战斗回合中处理
}

// ---------- 受伤 / 治疗 ----------
void Character::takeDamage(int amount)
{
    m_hp -= amount;
    if (m_hp < 0) m_hp = 0;
}

void Character::heal(int amount)
{
    m_hp += amount;
    if (m_hp > m_maxHp) m_hp = m_maxHp;
}

void Character::restoreMp(int amount)
{
    m_mp += amount;
    if (m_mp > m_maxMp) m_mp = m_maxMp;
}

void Character::healFull()
{
    m_hp = m_maxHp;
    m_mp = m_maxMp;
}

bool Character::isAlive() const
{
    return m_hp > 0;
}

// ---------- 属性叠加 ----------
// 用于装备穿戴/卸下、职业被动生效
void Character::addBonus(const StatBonus& bonus)
{
    m_maxHp    += bonus.hp;
    m_hp       += bonus.hp;
    m_maxMp    += bonus.mp;
    m_mp       += bonus.mp;
    m_strength += bonus.strength;
    m_agility  += bonus.agility;
    m_magic    += bonus.magic;
}
