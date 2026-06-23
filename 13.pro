QT += core gui multimedia multimediawidgets
greaterThan(QT_MAJOR_VERSION,4):QT+=widgets
CONFIG+=c++14

# 影子构建保障：将项目源码目录写入编译期宏
# resolveDataPath() 在 exe 目录找不到文件时，会回退到这里
DEFINES += SOURCE_DIR=\\\"$$PWD\\\"

SOURCES+= \
    BattleDialog.cpp \
    Character.cpp \
    Enemy.cpp \
    GameDialogs.cpp \
    GameScene.cpp \
    GameWidget.cpp \
    GameWorld_Battle.cpp \
    GameWorld_Endings.cpp \
    GameWorld_NPC.cpp \
    GameWorld_Plot.cpp \
    Inventory.cpp \
    Item.cpp \
    MusicManager.cpp \
    NPC.cpp \
    NPCChatDialog.cpp \
    Path.cpp \
    PathSelectDialog.cpp \
    Player.cpp \
    SceneClasses.cpp \
    ShopDialog.cpp \
    StatusWidget.cpp \
    main.cpp

HEADERS+= \
    ActionResult.h \
    AppPaths.h \
    BattleDialog.h \
    Character.h \
    Enemy.h \
    GameDialogs.h \
    GameScene.h \
    GameWidget.h \
    IMaouPath.h \
    Inventory.h \
    Item.h \
    MusicManager.h \
    NPC.h \
    NPCChatDialog.h \
    Path.h \
    PathSelectDialog.h \
    Player.h \
    ScenePanel.h \
    ShopDialog.h \
    StatusWidget.h \
    jrpg_style.h

DISTFILES+=1.wav 2.wav 3.wav 4.wav 5.wav enemies.cfg items.cfg npcs.cfg \
    picture/monster/Mine Guard.png \
    picture/monster/Warrior Phantom.png \
    picture/npc/lilis.png \
    picture/npc/maou.png \
    picture/npc/seling.png \
    picture/npc/soldier.png \
    picture/npc/wolf.png \
    picture/npc/zenos.png
