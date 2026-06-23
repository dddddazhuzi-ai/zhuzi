#include "Path.h"
#include "Player.h"

// ============================================================
// 五种魔王之道 — execute() 实现
// 伤害公式各有不同，体现职业差异化设计
// ============================================================

// ---------- 毁灭之道：崩界 ----------
// 力量×3 纯物理爆发，自伤 8 HP（高风险高回报）
ActionResult DestructionPath::execute(Player& user, Character& target)
{
    int damage = user.getStrength() * 3;
    target.takeDamage(damage);
    user.takeDamage(8);   // 反噬伤害
    return { true,
        QStringLiteral("崩界发动！造成 %1 点伤害，但你也被反噬。").arg(damage) };
}

// ---------- 影之道：虚空步 ----------
// 敏捷×2 + 15 暴击伤害（速度型，有保底下限）
ActionResult ShadowPath::execute(Player& user, Character& target)
{
    int damage = user.getAgility() * 2 + 15;
    target.takeDamage(damage);
    return { true,
        QStringLiteral("虚空步发动！你绕至敌后，造成 %1 点暴击伤害。").arg(damage) };
}

// ---------- 契约之道：万魔殿 ----------
// 魔力×2 + 20 魔法伤害（法师型，高固定加值）
ActionResult ContractPath::execute(Player& user, Character& target)
{
    int damage = user.getMagic() * 2 + 20;
    target.takeDamage(damage);
    return { true,
        QStringLiteral("万魔殿开启！恶魔幻影协战，造成 %1 点魔法伤害。").arg(damage) };
}

// ---------- 混沌之道：灾变骰子 ----------
// 10~80 真随机伤害（赌徒型，使用 QRandomGenerator）
ActionResult ChaosPath::execute(Player& /*user*/, Character& target)
{
    int damage = QRandomGenerator::global()->bounded(10, 81);
    target.takeDamage(damage);
    return { true,
        QStringLiteral("灾变骰子落下！混沌造成 %1 点随机伤害。").arg(damage) };
}

// ---------- 堕落圣骑士之道：神圣反叛 ----------
// 力量 + 魔力 + 20 双属性伤害（双修型）
ActionResult FallenKnightPath::execute(Player& user, Character& target)
{
    int damage = user.getStrength() + user.getMagic() + 20;
    target.takeDamage(damage);
    return { true,
        QStringLiteral("神圣反叛发动！圣暗双属性造成 %1 点伤害。").arg(damage) };
}

// ============================================================
// 工厂函数 — 按字符串 ID 创建对应职业实例
// ============================================================
std::unique_ptr<IMaouPath> createPathById(const QString& id)
{
    if (id == "destruction") return std::make_unique<DestructionPath>();
    if (id == "shadow")      return std::make_unique<ShadowPath>();
    if (id == "contract")    return std::make_unique<ContractPath>();
    if (id == "chaos")       return std::make_unique<ChaosPath>();
    if (id == "fallen")      return std::make_unique<FallenKnightPath>();
    return nullptr;
}
