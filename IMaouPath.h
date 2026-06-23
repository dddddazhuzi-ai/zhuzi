#ifndef IMAOUPATH_H
#define IMAOUPATH_H

#include <QString>
#include "ActionResult.h"
#include "Item.h"            // StatBonus 定义在这里

// 前向声明 — 避免循环依赖
class Player;
class Character;

// ============================================================
// IMaouPath — 魔王之道 策略接口
// 设计意图：5 种职业共用一个接口，Player 不依赖具体职业类
// ============================================================
class IMaouPath {
public:
    virtual ~IMaouPath() = default;

    // 发动职业技能
    virtual ActionResult execute(Player& user, Character& target) = 0;

    // 职业被动属性加成
    virtual StatBonus passiveBonus() const = 0;

    // === 以下方法为 UI 提供文字描述，避免硬编码 ===

    // 职业称号（如"毁灭之道"）
    virtual QString getTitle()       const = 0;
    // 技能名称（如"崩界"）
    virtual QString getSkillName()   const = 0;
    // 技能伤害描述（如"力量×3 单体伤害，自伤8HP"）
    virtual QString getSkillDesc()   const = 0;
    // 职业背景故事
    virtual QString getLore()        const = 0;
    // 被动加成文字（如"被动：HP+30 力量+8"）
    virtual QString getPassiveText() const = 0;
    // 唯一标识符（destruction / shadow / contract / chaos / fallen）
    virtual QString getId()          const = 0;
};

#endif // IMAOUPATH_H
