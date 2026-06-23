#ifndef PATH_H
#define PATH_H

#include "IMaouPath.h"     // 含 Player/Character 前向声明
// Player 前向声明已由 IMaouPath.h 提供 — execute() 在 Path.cpp 实现
#include <QRandomGenerator>
#include <memory>

// ============================================================
// 五种魔王之道 — 策略模式的具体实现
// 每个类提供：execute（特技）、passiveBonus（被动）、UI 描述方法
// ============================================================

// -------------------------------------------------------
// 1. 毁灭之道 — 高伤害、自伤代价
// -------------------------------------------------------
class DestructionPath : public IMaouPath {
public:
    ActionResult execute(Player& user, Character& target) override;

    StatBonus passiveBonus() const override
        { return { 30, 0, 8, 0, 0 }; }

    QString getTitle()       const override
        { return QStringLiteral("毁灭之道"); }
    QString getSkillName()   const override
        { return QStringLiteral("崩界"); }
    QString getSkillDesc()   const override
        { return QStringLiteral("力量×3 单体伤害，自伤8HP"); }
    QString getLore()        const override
        { return QStringLiteral("上古魔王崩界的传承者，以纯粹力量碾压一切。"); }
    QString getPassiveText() const override
        { return QStringLiteral("被动：HP+30 力量+8"); }
    QString getId()          const override
        { return "destruction"; }
};

// -------------------------------------------------------
// 2. 影之道 — 高敏捷、暴击
// -------------------------------------------------------
class ShadowPath : public IMaouPath {
public:
    ActionResult execute(Player& user, Character& target) override;

    StatBonus passiveBonus() const override
        { return { 0, 10, 0, 10, 0 }; }

    QString getTitle()       const override
        { return QStringLiteral("影之道"); }
    QString getSkillName()   const override
        { return QStringLiteral("虚空步"); }
    QString getSkillDesc()   const override
        { return QStringLiteral("敏捷×2+15 暴击伤害"); }
    QString getLore()        const override
        { return QStringLiteral("鬼魅般的暗杀者，在阴影中穿行，一击即退。"); }
    QString getPassiveText() const override
        { return QStringLiteral("被动：MP+10 敏捷+10"); }
    QString getId()          const override
        { return "shadow"; }
};

// -------------------------------------------------------
// 3. 契约之道 — 高魔力、法师型
// -------------------------------------------------------
class ContractPath : public IMaouPath {
public:
    ActionResult execute(Player& user, Character& target) override;

    StatBonus passiveBonus() const override
        { return { 0, 25, 0, 0, 10 }; }

    QString getTitle()       const override
        { return QStringLiteral("契约之道"); }
    QString getSkillName()   const override
        { return QStringLiteral("万魔殿"); }
    QString getSkillDesc()   const override
        { return QStringLiteral("魔力×2+20 魔法伤害"); }
    QString getLore()        const override
        { return QStringLiteral("与深渊恶魔签订契约，以魔力驾驭群魔。"); }
    QString getPassiveText() const override
        { return QStringLiteral("被动：MP+25 魔力+10"); }
    QString getId()          const override
        { return "contract"; }
};

// -------------------------------------------------------
// 4. 混沌之道 — 真随机、赌徒型
// -------------------------------------------------------
class ChaosPath : public IMaouPath {
public:
    ActionResult execute(Player& user, Character& target) override;

    StatBonus passiveBonus() const override
        { return { 10, 10, 4, 4, 4 }; }

    QString getTitle()       const override
        { return QStringLiteral("混沌之道"); }
    QString getSkillName()   const override
        { return QStringLiteral("灾变骰子"); }
    QString getSkillDesc()   const override
        { return QStringLiteral("10~80 随机伤害"); }
    QString getLore()        const override
        { return QStringLiteral("拥抱混乱的赌徒，每一次攻击都是命运的掷骰。"); }
    QString getPassiveText() const override
        { return QStringLiteral("被动：全属性+4 HP+10 MP+10"); }
    QString getId()          const override
        { return "chaos"; }
};

// -------------------------------------------------------
// 5. 堕落圣骑士之道 — 双修型
// -------------------------------------------------------
class FallenKnightPath : public IMaouPath {
public:
    ActionResult execute(Player& user, Character& target) override;

    StatBonus passiveBonus() const override
        { return { 20, 15, 5, 0, 6 }; }

    QString getTitle()       const override
        { return QStringLiteral("堕落圣骑士之道"); }
    QString getSkillName()   const override
        { return QStringLiteral("神圣反叛"); }
    QString getSkillDesc()   const override
        { return QStringLiteral("力量+魔力+20 双属性伤害"); }
    QString getLore()        const override
        { return QStringLiteral("背弃光明的圣骑士，圣暗双属性融于一身。"); }
    QString getPassiveText() const override
        { return QStringLiteral("被动：HP+20 MP+15 力量+5 魔力+6"); }
    QString getId()          const override
        { return "fallen"; }
};

// ============================================================
// 工厂函数 — 根据 ID 字符串创建对应职业实例
// ============================================================
std::unique_ptr<IMaouPath> createPathById(const QString& id);

#endif // PATH_H
