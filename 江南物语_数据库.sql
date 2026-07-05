-- ============================================================
-- 《江南物语》MySQL 数据库建表脚本
-- 版本: 1.0
-- 字符集: utf8mb4
-- ============================================================

-- 创建数据库
CREATE DATABASE IF NOT EXISTS jiangnan_story
    DEFAULT CHARACTER SET utf8mb4
    DEFAULT COLLATE utf8mb4_unicode_ci;

USE jiangnan_story;

-- ============================================================
-- 一、核心数据表
-- ============================================================

-- 1. 场景/地图表
DROP TABLE IF EXISTS scene;
CREATE TABLE scene (
    scene_id        TINYINT UNSIGNED  NOT NULL AUTO_INCREMENT  COMMENT '场景编号(对应地图编号1-13)',
    scene_name      VARCHAR(20)       NOT NULL                 COMMENT '场景名称，如南门、东门',
    function_type   VARCHAR(20)       NOT NULL                 COMMENT '功能类型: 逃学/任务领取/PK/随堂测验/期末考/宿舍/商店',
    has_ai          TINYINT(1)        NOT NULL DEFAULT 0       COMMENT '是否接入AI接口: 0否/1是',
    description     VARCHAR(200)      DEFAULT NULL             COMMENT '场景玩法描述',
    PRIMARY KEY (scene_id)
) ENGINE=InnoDB COMMENT='游戏场景/地图表';


-- 2. NPC表（含小BOSS、功能NPC）
DROP TABLE IF EXISTS npc;
CREATE TABLE npc (
    npc_id          SMALLINT UNSIGNED NOT NULL AUTO_INCREMENT  COMMENT 'NPC唯一ID',
    npc_name        VARCHAR(20)       NOT NULL                 COMMENT 'NPC名称',
    npc_type        VARCHAR(10)       NOT NULL                 COMMENT 'NPC类型: 小BOSS/大BOSS/人机/功能NPC',
    attribute       VARCHAR(10)       DEFAULT NULL             COMMENT '属性: 数学/体育/英语/编程 (NULL表示无战斗属性)',
    scene_id        TINYINT UNSIGNED  DEFAULT NULL             COMMENT '所属场景ID',
    base_hp         INT UNSIGNED      NOT NULL DEFAULT 100     COMMENT '基础血量',
    base_attack     INT UNSIGNED      NOT NULL DEFAULT 10      COMMENT '基础攻击力',
    level_min       TINYINT UNSIGNED  NOT NULL DEFAULT 1       COMMENT '最低等级',
    level_max       TINYINT UNSIGNED  NOT NULL DEFAULT 99      COMMENT '最高等级',
    skill_pool      VARCHAR(200)      DEFAULT NULL             COMMENT '技能池(逗号分隔skill_id)',
    ai_enabled      TINYINT(1)        NOT NULL DEFAULT 0       COMMENT '是否接入AI: 0否/1是',
    PRIMARY KEY (npc_id),
    KEY idx_npc_scene (scene_id),
    KEY idx_npc_type (npc_type),
    CONSTRAINT fk_npc_scene FOREIGN KEY (scene_id) REFERENCES scene(scene_id)
        ON DELETE SET NULL ON UPDATE CASCADE
) ENGINE=InnoDB COMMENT='NPC/怪物/对手表';


-- 3. 道具表
DROP TABLE IF EXISTS item;
CREATE TABLE item (
    item_id         SMALLINT UNSIGNED NOT NULL AUTO_INCREMENT  COMMENT '道具唯一ID',
    item_name       VARCHAR(30)       NOT NULL                 COMMENT '道具名称',
    item_type       VARCHAR(10)       NOT NULL                 COMMENT '道具类型: 食物/宿舍装饰品/角色装扮/药品',
    effect_type     VARCHAR(20)       NOT NULL                 COMMENT '效果类型: restore_hp_small/restore_hp_large/dorm_exp/charm',
    effect_value    INT               NOT NULL DEFAULT 0       COMMENT '效果数值',
    price           INT UNSIGNED      NOT NULL DEFAULT 0       COMMENT '购买价格(江南币)',
    rarity          TINYINT UNSIGNED  NOT NULL DEFAULT 1       COMMENT '稀有度: 1普通/2稀有/3珍贵/4传说',
    description     VARCHAR(100)      DEFAULT NULL             COMMENT '道具描述',
    PRIMARY KEY (item_id),
    KEY idx_item_type (item_type)
) ENGINE=InnoDB COMMENT='道具/物品表';


-- 4. 技能表
DROP TABLE IF EXISTS skill;
CREATE TABLE skill (
    skill_id        TINYINT UNSIGNED  NOT NULL AUTO_INCREMENT  COMMENT '技能唯一ID',
    skill_name      VARCHAR(30)       NOT NULL                 COMMENT '技能名称',
    attribute       VARCHAR(10)       NOT NULL                 COMMENT '所属属性: 数学/体育/英语/编程',
    skill_type      VARCHAR(10)       NOT NULL                 COMMENT '技能类型: 普攻/战技/大招',
    damage_ratio    DECIMAL(3,2)      NOT NULL DEFAULT 1.00    COMMENT '伤害倍率(相对基础攻击)',
    charge_need     TINYINT UNSIGNED  NOT NULL DEFAULT 0       COMMENT '释放所需充能次数(普攻为大招充能)',
    charge_provide  TINYINT UNSIGNED  NOT NULL DEFAULT 1       COMMENT '释放后提供的充能值(给上级技能)',
    description     VARCHAR(100)      DEFAULT NULL             COMMENT '技能描述',
    PRIMARY KEY (skill_id),
    KEY idx_skill_attr (attribute),
    KEY idx_skill_type (skill_type)
) ENGINE=InnoDB COMMENT='技能表';


-- 5. 萌宠表
DROP TABLE IF EXISTS pet;
CREATE TABLE pet (
    pet_id          TINYINT UNSIGNED  NOT NULL AUTO_INCREMENT  COMMENT '萌宠唯一ID',
    pet_name        VARCHAR(20)       NOT NULL                 COMMENT '萌宠名称',
    trigger_scene   VARCHAR(50)       NOT NULL                 COMMENT '可触发的场景',
    shield_duration TINYINT UNSIGNED  NOT NULL DEFAULT 1       COMMENT '护盾持续回合数',
    description     VARCHAR(100)      DEFAULT NULL             COMMENT '萌宠描述',
    PRIMARY KEY (pet_id)
) ENGINE=InnoDB COMMENT='萌宠表';


-- 6. 成就/称号表
DROP TABLE IF EXISTS achievement;
CREATE TABLE achievement (
    achievement_id  TINYINT UNSIGNED  NOT NULL AUTO_INCREMENT  COMMENT '成就唯一ID',
    title           VARCHAR(20)       NOT NULL                 COMMENT '称号名称',
    condition_type  VARCHAR(20)       NOT NULL                 COMMENT '条件类型: boss_kills/player_level/dorm_level/academic_year',
    condition_value INT UNSIGNED      NOT NULL                 COMMENT '条件数值(击败次数/等级/学年等)',
    description     VARCHAR(100)      DEFAULT NULL             COMMENT '成就描述',
    PRIMARY KEY (achievement_id)
) ENGINE=InnoDB COMMENT='成就/称号表';


-- 7. 天气/BUFF表
DROP TABLE IF EXISTS weather_buff;
CREATE TABLE weather_buff (
    weather_id      TINYINT UNSIGNED  NOT NULL AUTO_INCREMENT  COMMENT '天气唯一ID',
    weather_name    VARCHAR(10)       NOT NULL                 COMMENT '天气名称: 雨天/大雾/暴雪/晴天',
    buff_type       VARCHAR(20)       NOT NULL                 COMMENT 'BUFF类型: attack_down/attack_up/hp_down/hp_up',
    buff_ratio      DECIMAL(3,2)      NOT NULL                 COMMENT 'BUFF倍率(0.5=减半, 2.0=翻倍)',
    description     VARCHAR(100)      DEFAULT NULL             COMMENT 'BUFF描述',
    PRIMARY KEY (weather_id)
) ENGINE=InnoDB COMMENT='天气/环境BUFF表';


-- 8. 考试类型表
DROP TABLE IF EXISTS exam_type;
CREATE TABLE exam_type (
    exam_id         TINYINT UNSIGNED  NOT NULL AUTO_INCREMENT  COMMENT '考试类型唯一ID',
    exam_name       VARCHAR(10)       NOT NULL                 COMMENT '考试名称: 随堂测验/重修/期末考/PK',
    scene_id        TINYINT UNSIGNED  DEFAULT NULL             COMMENT '触发场景ID',
    opponent_type   VARCHAR(10)       NOT NULL                 COMMENT '对手类型: 小BOSS/大BOSS/人机',
    reward_type     VARCHAR(20)       DEFAULT NULL             COMMENT '奖励类型',
    reward_desc     VARCHAR(100)      DEFAULT NULL             COMMENT '奖励描述',
    PRIMARY KEY (exam_id),
    KEY idx_exam_scene (scene_id),
    CONSTRAINT fk_exam_scene FOREIGN KEY (scene_id) REFERENCES scene(scene_id)
        ON DELETE SET NULL ON UPDATE CASCADE
) ENGINE=InnoDB COMMENT='考试类型表';


-- 9. 商店表
DROP TABLE IF EXISTS shop;
CREATE TABLE shop (
    shop_id         TINYINT UNSIGNED  NOT NULL AUTO_INCREMENT  COMMENT '商店唯一ID',
    shop_name       VARCHAR(20)       NOT NULL                 COMMENT '商店名称: 杂物社/衣帽社/零食店',
    shop_type       VARCHAR(20)       NOT NULL                 COMMENT '商店类型: furniture(家具)/costume(时装)/food(食物)',
    scene_id        TINYINT UNSIGNED  NOT NULL                 COMMENT '所属场景ID(商业区)',
    description     VARCHAR(100)      DEFAULT NULL             COMMENT '商店描述',
    PRIMARY KEY (shop_id),
    KEY idx_shop_scene (scene_id),
    CONSTRAINT fk_shop_scene FOREIGN KEY (scene_id) REFERENCES scene(scene_id)
        ON DELETE CASCADE ON UPDATE CASCADE
) ENGINE=InnoDB COMMENT='商店表';


-- 10. 商店-道具关联表(多对多)
DROP TABLE IF EXISTS shop_item;
CREATE TABLE shop_item (
    id              INT UNSIGNED      NOT NULL AUTO_INCREMENT,
    shop_id         TINYINT UNSIGNED  NOT NULL                 COMMENT '商店ID',
    item_id         SMALLINT UNSIGNED NOT NULL                 COMMENT '道具ID',
    stock           INT UNSIGNED      NOT NULL DEFAULT 999     COMMENT '库存(-1表示无限)',
    PRIMARY KEY (id),
    UNIQUE KEY uk_shop_item (shop_id, item_id),
    CONSTRAINT fk_si_shop FOREIGN KEY (shop_id) REFERENCES shop(shop_id)
        ON DELETE CASCADE ON UPDATE CASCADE,
    CONSTRAINT fk_si_item FOREIGN KEY (item_id) REFERENCES item(item_id)
        ON DELETE CASCADE ON UPDATE CASCADE
) ENGINE=InnoDB COMMENT='商店售卖道具关联表';


-- 11. 任务定义表
DROP TABLE IF EXISTS quest;
CREATE TABLE quest (
    quest_id            SMALLINT UNSIGNED NOT NULL AUTO_INCREMENT  COMMENT '任务唯一ID',
    quest_name          VARCHAR(40)       NOT NULL                 COMMENT '任务名称',
    quest_type          VARCHAR(10)       NOT NULL                 COMMENT '任务类型: 主线/支线/日常/逃学/收集/挑战',
    scene_id            TINYINT UNSIGNED  DEFAULT NULL             COMMENT '领取任务的场景(至善楼=3)',
    npc_id              SMALLINT UNSIGNED DEFAULT NULL             COMMENT '发布任务的NPC(教导主任=3)',
    description         VARCHAR(200)      NOT NULL                 COMMENT '任务描述',
    objective_type      VARCHAR(20)       NOT NULL                 COMMENT '目标类型: defeat_npc/collect_item/reach_level/pass_exam/escape_count/use_item',
    objective_target    INT UNSIGNED      NOT NULL DEFAULT 0       COMMENT '目标ID(npc_id/item_id/scene_id/exam_id)',
    objective_count     INT UNSIGNED      NOT NULL DEFAULT 1       COMMENT '需要完成的次数/数量',
    prerequisite_quest  SMALLINT UNSIGNED DEFAULT NULL             COMMENT '前置任务ID(NULL=无前置)',
    min_level           TINYINT UNSIGNED  NOT NULL DEFAULT 1       COMMENT '最低接取等级',
    reward_coins        INT UNSIGNED      NOT NULL DEFAULT 0       COMMENT '奖励江南币',
    reward_exp          INT UNSIGNED      NOT NULL DEFAULT 0       COMMENT '奖励经验值',
    reward_item_id      SMALLINT UNSIGNED DEFAULT NULL             COMMENT '奖励道具ID',
    reward_item_qty     INT UNSIGNED      NOT NULL DEFAULT 1       COMMENT '奖励道具数量',
    is_repeatable       TINYINT(1)        NOT NULL DEFAULT 0       COMMENT '是否可重复接取: 0否/1是',
    PRIMARY KEY (quest_id),
    KEY idx_quest_type (quest_type),
    KEY idx_quest_scene (scene_id),
    KEY idx_quest_npc (npc_id),
    CONSTRAINT fk_quest_scene FOREIGN KEY (scene_id) REFERENCES scene(scene_id)
        ON DELETE SET NULL ON UPDATE CASCADE,
    CONSTRAINT fk_quest_npc FOREIGN KEY (npc_id) REFERENCES npc(npc_id)
        ON DELETE SET NULL ON UPDATE CASCADE,
    CONSTRAINT fk_quest_prereq FOREIGN KEY (prerequisite_quest) REFERENCES quest(quest_id)
        ON DELETE SET NULL ON UPDATE CASCADE
) ENGINE=InnoDB COMMENT='任务定义表';


-- ============================================================
-- 二、玩家相关表
-- ============================================================

-- 11. 玩家主表
DROP TABLE IF EXISTS player;
CREATE TABLE player (
    player_id       INT UNSIGNED      NOT NULL AUTO_INCREMENT  COMMENT '玩家唯一ID',
    player_name     VARCHAR(30)       NOT NULL                 COMMENT '玩家昵称',
    gender          CHAR(1)           NOT NULL DEFAULT 'M'     COMMENT '性别: M男/F女',
    level           TINYINT UNSIGNED  NOT NULL DEFAULT 1       COMMENT '玩家等级',
    exp             INT UNSIGNED      NOT NULL DEFAULT 0       COMMENT '当前经验值',
    current_hp      INT UNSIGNED      NOT NULL DEFAULT 100     COMMENT '当前生命值',
    max_hp          INT UNSIGNED      NOT NULL DEFAULT 100     COMMENT '最大生命值',
    base_attack     INT UNSIGNED      NOT NULL DEFAULT 10      COMMENT '基础攻击力',
    charm           INT UNSIGNED      NOT NULL DEFAULT 0       COMMENT '魅力值',
    jiangnan_coins  INT UNSIGNED      NOT NULL DEFAULT 0       COMMENT '江南币',
    academic_year   TINYINT UNSIGNED  NOT NULL DEFAULT 0       COMMENT '当前学年(0-3，每10级一学年)',
    truancy_rate    DECIMAL(5,2)      NOT NULL DEFAULT 0.00    COMMENT '逃学成功率(%)',
    dorm_level      TINYINT UNSIGNED  NOT NULL DEFAULT 1       COMMENT '宿舍等级',
    dorm_exp        INT UNSIGNED      NOT NULL DEFAULT 0       COMMENT '宿舍经验值',
    current_title   VARCHAR(20)       DEFAULT NULL             COMMENT '当前佩戴称号',
    created_at      DATETIME          NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '创建时间',
    updated_at      DATETIME          NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP COMMENT '更新时间',
    PRIMARY KEY (player_id),
    UNIQUE KEY uk_player_name (player_name)
) ENGINE=InnoDB COMMENT='玩家主表';


-- 12. 玩家背包表
DROP TABLE IF EXISTS player_inventory;
CREATE TABLE player_inventory (
    id              INT UNSIGNED      NOT NULL AUTO_INCREMENT,
    player_id       INT UNSIGNED      NOT NULL                 COMMENT '玩家ID',
    item_id         SMALLINT UNSIGNED NOT NULL                 COMMENT '道具ID',
    quantity        INT UNSIGNED      NOT NULL DEFAULT 1       COMMENT '持有数量',
    PRIMARY KEY (id),
    UNIQUE KEY uk_player_item (player_id, item_id),
    CONSTRAINT fk_pi_player FOREIGN KEY (player_id) REFERENCES player(player_id)
        ON DELETE CASCADE ON UPDATE CASCADE,
    CONSTRAINT fk_pi_item FOREIGN KEY (item_id) REFERENCES item(item_id)
        ON DELETE CASCADE ON UPDATE CASCADE
) ENGINE=InnoDB COMMENT='玩家背包/道具栏';


-- 13. 玩家技能表
DROP TABLE IF EXISTS player_skill;
CREATE TABLE player_skill (
    id              INT UNSIGNED      NOT NULL AUTO_INCREMENT,
    player_id       INT UNSIGNED      NOT NULL                 COMMENT '玩家ID',
    skill_id        TINYINT UNSIGNED  NOT NULL                 COMMENT '技能ID',
    is_equipped     TINYINT(1)        NOT NULL DEFAULT 1       COMMENT '是否装备: 0否/1是',
    charge_count    TINYINT UNSIGNED  NOT NULL DEFAULT 0       COMMENT '当前充能计数',
    PRIMARY KEY (id),
    UNIQUE KEY uk_player_skill (player_id, skill_id),
    CONSTRAINT fk_ps_player FOREIGN KEY (player_id) REFERENCES player(player_id)
        ON DELETE CASCADE ON UPDATE CASCADE,
    CONSTRAINT fk_ps_skill FOREIGN KEY (skill_id) REFERENCES skill(skill_id)
        ON DELETE CASCADE ON UPDATE CASCADE
) ENGINE=InnoDB COMMENT='玩家技能表';


-- 14. 玩家萌宠表
DROP TABLE IF EXISTS player_pet;
CREATE TABLE player_pet (
    id              INT UNSIGNED      NOT NULL AUTO_INCREMENT,
    player_id       INT UNSIGNED      NOT NULL                 COMMENT '玩家ID',
    pet_id          TINYINT UNSIGNED  NOT NULL                 COMMENT '萌宠ID',
    is_active       TINYINT(1)        NOT NULL DEFAULT 0       COMMENT '是否出战: 0否/1是',
    obtained_at     DATETIME          NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '获得时间',
    PRIMARY KEY (id),
    UNIQUE KEY uk_player_pet (player_id, pet_id),
    CONSTRAINT fk_pp_player FOREIGN KEY (player_id) REFERENCES player(player_id)
        ON DELETE CASCADE ON UPDATE CASCADE,
    CONSTRAINT fk_pp_pet FOREIGN KEY (pet_id) REFERENCES pet(pet_id)
        ON DELETE CASCADE ON UPDATE CASCADE
) ENGINE=InnoDB COMMENT='玩家萌宠表';


-- 15. 玩家成就表
DROP TABLE IF EXISTS player_achievement;
CREATE TABLE player_achievement (
    id              INT UNSIGNED      NOT NULL AUTO_INCREMENT,
    player_id       INT UNSIGNED      NOT NULL                 COMMENT '玩家ID',
    achievement_id  TINYINT UNSIGNED  NOT NULL                 COMMENT '成就ID',
    unlocked_at     DATETIME          NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '解锁时间',
    PRIMARY KEY (id),
    UNIQUE KEY uk_player_achieve (player_id, achievement_id),
    CONSTRAINT fk_pa_player FOREIGN KEY (player_id) REFERENCES player(player_id)
        ON DELETE CASCADE ON UPDATE CASCADE,
    CONSTRAINT fk_pa_achievement FOREIGN KEY (achievement_id) REFERENCES achievement(achievement_id)
        ON DELETE CASCADE ON UPDATE CASCADE
) ENGINE=InnoDB COMMENT='玩家成就解锁表';


-- 16. 玩家任务进度表
DROP TABLE IF EXISTS player_quest;
CREATE TABLE player_quest (
    id                  INT UNSIGNED      NOT NULL AUTO_INCREMENT,
    player_id           INT UNSIGNED      NOT NULL                 COMMENT '玩家ID',
    quest_id            SMALLINT UNSIGNED NOT NULL                 COMMENT '任务ID',
    status              VARCHAR(10)       NOT NULL DEFAULT '进行中' COMMENT '状态: 进行中/已完成/已领奖/已放弃',
    current_progress    INT UNSIGNED      NOT NULL DEFAULT 0       COMMENT '当前进度(已完成次数)',
    accepted_at         DATETIME          NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '接取时间',
    completed_at        DATETIME          DEFAULT NULL             COMMENT '完成时间',
    rewarded_at         DATETIME          DEFAULT NULL             COMMENT '领奖时间',
    PRIMARY KEY (id),
    UNIQUE KEY uk_player_quest_active (player_id, quest_id, status),
    KEY idx_pq_player (player_id),
    KEY idx_pq_status (status),
    CONSTRAINT fk_pq_player FOREIGN KEY (player_id) REFERENCES player(player_id)
        ON DELETE CASCADE ON UPDATE CASCADE,
    CONSTRAINT fk_pq_quest FOREIGN KEY (quest_id) REFERENCES quest(quest_id)
        ON DELETE CASCADE ON UPDATE CASCADE
) ENGINE=InnoDB COMMENT='玩家任务进度表';


-- 17. 战斗记录表
DROP TABLE IF EXISTS battle_log;
CREATE TABLE battle_log (
    log_id          BIGINT UNSIGNED   NOT NULL AUTO_INCREMENT  COMMENT '战斗记录ID',
    player_id       INT UNSIGNED      NOT NULL                 COMMENT '玩家ID',
    opponent_id     SMALLINT UNSIGNED NOT NULL                 COMMENT '对手NPC ID',
    exam_id         TINYINT UNSIGNED  DEFAULT NULL             COMMENT '考试类型ID',
    weather_id      TINYINT UNSIGNED  DEFAULT NULL             COMMENT '天气BUFF ID',
    player_won      TINYINT(1)        NOT NULL                 COMMENT '玩家是否胜利: 0败/1胜',
    reward_coins    INT UNSIGNED      NOT NULL DEFAULT 0       COMMENT '奖励江南币',
    reward_exp      INT UNSIGNED      NOT NULL DEFAULT 0       COMMENT '奖励经验值',
    battle_at       DATETIME          NOT NULL DEFAULT CURRENT_TIMESTAMP COMMENT '战斗时间',
    PRIMARY KEY (log_id),
    KEY idx_log_player (player_id),
    KEY idx_log_time (battle_at),
    CONSTRAINT fk_bl_player FOREIGN KEY (player_id) REFERENCES player(player_id)
        ON DELETE CASCADE ON UPDATE CASCADE
) ENGINE=InnoDB COMMENT='战斗记录表';


-- ============================================================
-- 三、初始化数据
-- ============================================================

-- 场景数据
INSERT INTO scene (scene_id, scene_name, function_type, has_ai, description) VALUES
(1,  '南门',    '逃学',   0, '点购外卖→补充生命值→与小BOSS打架'),
(2,  '三食堂',  '逃学',   0, '忆江南→补充生命值→与小BOSS打架'),
(3,  '至善楼',  '任务领取', 1, '教导主任发配任务，接入AI接口'),
(4,  '东门',    '逃学',   0, '点购外卖→补充生命值→与小BOSS打架'),
(5,  '曲水桥',  'PK',     1, '人机小鼋PK，接入AI接口'),
(6,  '校医院',  '逃学',   0, '攻击力层级递增：住院医师<临床医师<主任医师'),
(7,  '体育馆',  '随堂测验', 0, '体测→与小BOSS打架'),
(8,  '北门',    '逃学',   0, '点购外卖→补充生命值→与小BOSS打架'),
(9,  '教学楼',  '随堂测验', 0, '随机上线数学老师/英语老师'),
(10, '人机学院','随堂测验/期末考', 1, '编程老师(随堂)/江小智(期末)，接入AI接口'),
(11, '西北操场','PK',     0, '人机篮球架先生PK'),
(12, '宿舍',    '宿舍',   0, '萌宠/衣柜/背包/家具'),
(13, '商业区',  '商店',   0, '杂物社/衣帽社/零食店');


-- NPC数据
INSERT INTO npc (npc_id, npc_name, npc_type, attribute, scene_id, base_hp, base_attack, level_min, level_max, skill_pool, ai_enabled) VALUES
(1,  '外卖员',       '小BOSS', '体育', 1,  80,  8,  1,  10, '7,8,9',   0),   -- 南门
(2,  '厨师',         '小BOSS', '数学', 2,  100, 10, 1,  15, '1,2,3',   0),   -- 三食堂
(3,  '教导主任',     '功能NPC', NULL,  3,  0,   0,  0,  0,  NULL,       1),   -- 至善楼(发任务)
(4,  '保安大叔',     '小BOSS', '英语', 4,  90,  9,  1,  12, '4,5,6',   0),   -- 东门
(5,  '人机小鼋',     '人机',   NULL,  5,  100, 10, 1,  99, 'RANDOM',   1),   -- 曲水桥
(6,  '住院医师',     '小BOSS', '编程', 6,  70,  7,  1,  8,  '10,11,12', 0),   -- 校医院
(7,  '临床医师',     '小BOSS', '编程', 6,  90,  9,  5,  15, '10,11,12', 0),
(8,  '主任医师',     '小BOSS', '编程', 6,  120, 12, 10, 20, '10,11,12', 0),
(9,  '体育老师',     '小BOSS', '体育', 7,  110, 11, 3,  18, '7,8,9',   0),   -- 体育馆
(10, '小黄车',       '小BOSS', '数学', 8,  85,  8,  1,  10, '1,2,3',   0),   -- 北门
(11, '数学老师',     '小BOSS', '数学', 9,  100, 12, 5,  20, '1,2,3',   0),   -- 教学楼
(12, '英语老师',     '小BOSS', '英语', 9,  100, 12, 5,  20, '4,5,6',   0),   -- 教学楼
(13, '编程老师',     '小BOSS', '编程', 10, 110, 13, 8,  25, '10,11,12', 0),   -- 人机学院
(14, '江小智',       '大BOSS', 'RANDOM', 10, 300, 30, 15, 99, 'ALL',  1),   -- 人机学院(期末)
(15, '人机篮球架先生','人机',  'RANDOM', 11, 100, 10, 1,  99, 'RANDOM', 0),   -- 西北操场
(16, '商店老板',     '功能NPC', NULL,  13, 0,   0,  0,  0,  NULL,       0);   -- 商业区


-- 技能数据
INSERT INTO skill (skill_id, skill_name, attribute, skill_type, damage_ratio, charge_need, charge_provide, description) VALUES
-- 数学系
(1,  '一阶微分斩',        '数学', '普攻', 1.00, 0, 1, '数学普攻，为战技充能'),
(2,  '环路积分斩击',      '数学', '战技', 1.50, 3, 1, '数学战技，需3次普攻充能，为大招充能'),
(3,  '拉格朗日极值审判',  '数学', '大招', 3.00, 3, 0, '数学大招，需3次战技充能'),
-- 体育系
(4,  '轻摆连击',          '体育', '普攻', 1.00, 0, 1, '体育普攻，为战技充能'),
(5,  '快攻平击',          '体育', '战技', 1.50, 3, 1, '体育战技，需3次普攻充能，为大招充能'),
(6,  '冠军决胜一击',      '体育', '大招', 3.00, 3, 0, '体育大招，需3次战技充能'),
-- 英语系
(7,  '单词速击',          '英语', '普攻', 1.00, 0, 1, '英语普攻，为战技充能'),
(8,  '固定搭配禁锢',      '英语', '战技', 1.50, 3, 1, '英语战技，需3次普攻充能，为大招充能'),
(9,  '四六级满分绝杀',    '英语', '大招', 3.00, 3, 0, '英语大招，需3次战技充能'),
-- 编程系
(10, '赋值连击',          '编程', '普攻', 1.00, 0, 1, '编程普攻，为战技充能'),
(11, '数组阵列横扫',      '编程', '战技', 1.50, 3, 1, '编程战技，需3次普攻充能，为大招充能'),
(12, '函数全域调度裁决',  '编程', '大招', 3.00, 3, 0, '编程大招，需3次战技充能');


-- 道具数据
INSERT INTO item (item_id, item_name, item_type, effect_type, effect_value, price, rarity, description) VALUES
-- 食物类
(1,  '外卖便当',    '食物',  'restore_hp_small', 20,  5,   1, '恢复20点生命值'),
(2,  '忆江南套餐',  '食物',  'restore_hp_small', 30,  8,   1, '恢复30点生命值'),
(3,  '能量棒',      '食物',  'restore_hp_small', 15,  3,   1, '恢复15点生命值'),
-- 药品类
(4,  '生命药水',    '药品',  'restore_hp_large', 50,  15,  2, '恢复50点生命值'),
(5,  '大生命药水',  '药品',  'restore_hp_large', 100, 30,  3, '恢复100点生命值'),
(6,  '急救包',      '药品',  'restore_hp_large', 200, 50,  4, '恢复200点生命值'),
-- 宿舍装饰品类
(7,  '基础台灯',    '宿舍装饰品', 'dorm_exp', 10,  10,  1, '提供10点宿舍经验'),
(8,  '精美壁画',    '宿舍装饰品', 'dorm_exp', 30,  30,  2, '提供30点宿舍经验'),
(9,  '豪华沙发',    '宿舍装饰品', 'dorm_exp', 50,  60,  3, '提供50点宿舍经验'),
(10, '星空投影仪',  '宿舍装饰品', 'dorm_exp', 100, 120, 4, '提供100点宿舍经验'),
-- 角色装扮类
(11, '简约T恤',    '角色装扮', 'charm', 5,   10,  1, '魅力+5'),
(12, '潮流卫衣',   '角色装扮', 'charm', 10,  25,  2, '魅力+10'),
(13, '设计师外套', '角色装扮', 'charm', 20,  50,  3, '魅力+20'),
(14, '限量联名款', '角色装扮', 'charm', 40,  100, 4, '魅力+40');


-- 萌宠数据
INSERT INTO pet (pet_id, pet_name, trigger_scene, shield_duration, description) VALUES
(1, '校园流浪猫', '宿舍附近',        2, '在宿舍附近可触发拾取，提供2回合护盾'),
(2, '黑天鹅',     '曲水桥/图书馆附近', 3, '在曲水桥或图书馆附近可触发拾取，提供3回合护盾');


-- 成就/称号数据
INSERT INTO achievement (achievement_id, title, condition_type, condition_value, description) VALUES
(1,  '院级学习之星',  'boss_kills',     10, '击败大BOSS 10次'),
(2,  '院级三好学生',  'academic_year',  1,  '完成第一学年'),
(3,  '江苏十佳大学生','academic_year',  3,  '获得毕业证书(完成三学年)'),
(4,  '三星宿舍',      'dorm_level',     10, '宿舍等级达到10级'),
(5,  '人机之星',      'player_level',   10, '玩家等级达到10级'),
(6,  '校级学习之星',  'boss_kills',     20, '击败大BOSS 20次'),
(7,  '校级三好学生',  'academic_year',  2,  '完成第二学年'),
(8,  '四星宿舍',      'dorm_level',     20, '宿舍等级达到20级'),
(9,  '江南之星',      'player_level',   20, '玩家等级达到20级'),
(10, '市级学习之星',  'boss_kills',     30, '击败大BOSS 30次'),
(11, '市级三好学生',  'academic_year',  3,  '完成第三学年'),
(12, '五星宿舍',      'dorm_level',     30, '宿舍等级达到30级'),
(13, '无锡之星',      'player_level',   30, '玩家等级达到30级');


-- 天气/BUFF数据
INSERT INTO weather_buff (weather_id, weather_name, buff_type, buff_ratio, description) VALUES
(1, '雨天', 'attack_down', 0.70, '攻击力降至70%'),
(2, '大雾', 'attack_up',   2.00, '攻击力提升至200%'),
(3, '暴雪', 'hp_down',     0.70, '血量降至70%'),
(4, '晴天', 'hp_up',       1.30, '血量提升至130%');


-- 考试类型数据
INSERT INTO exam_type (exam_id, exam_name, scene_id, opponent_type, reward_type, reward_desc) VALUES
(1, '随堂测验', 9,  '小BOSS', 'item',       '宿舍装饰品/角色服饰/生命药水'),
(2, '随堂测验', 7,  '小BOSS', 'item',       '宿舍装饰品/角色服饰/生命药水'),
(3, '随堂测验', 10, '小BOSS', 'item',       '宿舍装饰品/角色服饰/生命药水'),
(4, '期末考',   10, '大BOSS', 'coins',      '江南币'),
(5, '重修',     NULL,'大BOSS', 'coins',      '少量江南币(大BOSS属性降低)'),
(6, 'PK',       5,  '人机',   'exp_hp_atk','经验值+涨血条+攻击力'),
(7, 'PK',       11, '人机',   'exp_hp_atk','经验值+涨血条+攻击力');


-- 商店数据
INSERT INTO shop (shop_id, shop_name, shop_type, scene_id, description) VALUES
(1, '杂物社', 'furniture', 13, '购买宿舍装饰品，提升宿舍经验'),
(2, '衣帽社', 'costume',   13, '购买角色装扮，提高魅力值'),
(3, '零食店', 'food',      13, '购买食物类道具，补充生命值');


-- 商店-道具关联数据
INSERT INTO shop_item (shop_id, item_id, stock) VALUES
-- 杂物社：宿舍装饰品 + 药品
(1, 7,  999), (1, 8,  999), (1, 9,  500), (1, 10, 100),
(1, 4,  999), (1, 5,  500), (1, 6,  200),
-- 衣帽社：角色装扮
(2, 11, 999), (2, 12, 999), (2, 13, 500), (2, 14, 100),
-- 零食店：食物 + 药品
(3, 1,  999), (3, 2,  999), (3, 3,  999),
(3, 4,  999), (3, 5,  500);


-- 任务数据
INSERT INTO quest (quest_id, quest_name, quest_type, scene_id, npc_id, description, objective_type, objective_target, objective_count, prerequisite_quest, min_level, reward_coins, reward_exp, reward_item_id, reward_item_qty, is_repeatable) VALUES
-- ★ 主线任务(按学年递进)
(1,  '新生报到',          '主线', 3,  3,  '前往至善楼找教导主任报到',                    'reach_level',  0,  1,  NULL, 1,  50,   20,  1,  3, 0),
(2,  '初出茅庐-南门',     '主线', 3,  3,  '在南门完成1次逃学',                          'escape_count',  1,  1,  1,    2,  100,  50,  4,  1, 0),
(3,  '美食探索-三食堂',   '主线', 3,  3,  '在三食堂完成1次逃学',                        'escape_count',  2,  1,  2,    3,  100,  50,  2,  2, 0),
(4,  '运动健将',          '主线', 3,  3,  '在体育馆完成1次随堂测验',                    'pass_exam',     2,  1,  3,    4,  150,  80,  7,  1, 0),
(5,  '学海无涯-教学楼',   '主线', 3,  3,  '在教学楼完成1次随堂测验',                    'pass_exam',     1,  1,  4,    5,  150,  80,  4,  2, 0),
(6,  '编程入门',          '主线', 3,  3,  '在人机学院完成1次随堂测验',                  'pass_exam',     3,  1,  5,    8,  200,  100, 11, 1, 0),
(7,  '期末挑战',          '主线', 3,  3,  '在人机学院击败大BOSS江小智1次',              'defeat_npc',    14, 1,  6,    10, 500,  300, 5,  2, 0),
(8,  '第一学年结业',      '主线', 3,  3,  '达到10级完成第一学年',                      'reach_level',   10, 1,  7,    10, 300,  200, 8,  1, 0),
(9,  '再接再厉',          '主线', 3,  3,  '击败江小智10次',                            'defeat_npc',    14, 10, 8,    15, 1000, 500, 13, 1, 0),
(10, '第二学年结业',      '主线', 3,  3,  '达到20级完成第二学年',                      'reach_level',   20, 1,  9,    20, 500,  300, 9,  1, 0),
(11, '强者之路',          '主线', 3,  3,  '击败江小智20次',                            'defeat_npc',    14, 20, 10,   25, 2000, 800, 14, 1, 0),
(12, '毕业设计',          '主线', 3,  3,  '达到30级完成全部学业',                      'reach_level',   30, 1,  11,   30, 3000, 1000,10, 1, 0),

-- ★ 支线任务
(13, '宿舍达人',          '支线', 3,  3,  '将宿舍升至10级获得三星宿舍称号',              'reach_level',   0,  10, NULL, 5,  200,  100, 7,  2, 0),
(14, '装饰大师',          '支线', 3,  3,  '使用5次宿舍装饰品',                          'use_item',      7,  5,  13,   5,  150,  80,  8,  1, 0),
(15, '魅力无限',          '支线', 3,  3,  '使用3次角色装扮',                            'use_item',      11, 3,  NULL, 3,  150,  80,  12, 1, 0),
(16, '宠物伙伴-猫咪',     '支线', 3,  3,  '在宿舍附近拾取校园流浪猫',                  'collect_item',  0,  1,  NULL, 2,  100,  50,  3,  2, 0),
(17, '宠物伙伴-天鹅',     '支线', 3,  3,  '在曲水桥或图书馆附近拾取黑天鹅',            'collect_item',  0,  1,  16,   5,  200,  100, 6,  1, 0),
(18, 'PK达人',            '支线', 3,  3,  '在曲水桥PK胜利5次',                         'defeat_npc',    5,  5,  NULL, 3,  300,  150, 4,  3, 0),
(19, '篮球高手',          '支线', 3,  3,  '在西北操场PK胜利5次',                       'defeat_npc',    15, 5,  NULL, 3,  300,  150, 5,  2, 0),

-- ★ 日常任务(可重复)
(20, '每日逃学',          '日常', 3,  3,  '完成1次任意场景逃学',                        'escape_count',  0,  1,  NULL, 1,  30,   15,  1,  1, 1),
(21, '每日学习',          '日常', 3,  3,  '完成1次任意随堂测验',                        'pass_exam',     0,  1,  NULL, 1,  30,   15,  4,  1, 1),
(22, '每日PK',            '日常', 3,  3,  '完成1次任意场景PK',                          'defeat_npc',    0,  1,  NULL, 1,  40,   20,  3,  1, 1),
(23, '每日消费',          '日常', 3,  3,  '在商店购买1次物品',                          'use_item',      0,  1,  NULL, 1,  20,   10,  1,  1, 1),

-- ★ 挑战任务(可重复)
(24, '逃学威龙',          '挑战', 3,  3,  '累计逃学成功10次',                          'escape_count',  0,  10, NULL, 3,  500,  200, 10, 1, 1),
(25, '学霸认证',          '挑战', 3,  3,  '累计通过随堂测验10次',                      'pass_exam',     0,  10, NULL, 3,  500,  200, 9,  1, 1),
(26, '战神降临',          '挑战', 3,  3,  '累计击败大BOSS江小智50次',                  'defeat_npc',    14, 50, NULL, 20, 5000, 1000,14, 1, 1);


-- ============================================================
-- 四、常用存储过程
-- ============================================================

DELIMITER //

-- 4.1 创建新玩家
DROP PROCEDURE IF EXISTS sp_create_player//
CREATE PROCEDURE sp_create_player(
    IN  p_name     VARCHAR(30),
    IN  p_gender   CHAR(1),
    OUT p_player_id INT UNSIGNED
)
BEGIN
    INSERT INTO player (player_name, gender) VALUES (p_name, p_gender);
    SET p_player_id = LAST_INSERT_ID();
END//


-- 4.2 获取玩家完整信息
DROP PROCEDURE IF EXISTS sp_get_player_info//
CREATE PROCEDURE sp_get_player_info(
    IN p_player_id INT UNSIGNED
)
BEGIN
    SELECT * FROM player WHERE player_id = p_player_id;
END//


-- 4.3 获取场景所有NPC
DROP PROCEDURE IF EXISTS sp_get_scene_npcs//
CREATE PROCEDURE sp_get_scene_npcs(
    IN p_scene_id TINYINT UNSIGNED
)
BEGIN
    SELECT npc_id, npc_name, npc_type, attribute, base_hp, base_attack
    FROM npc
    WHERE scene_id = p_scene_id;
END//


-- 4.4 获取玩家背包物品
DROP PROCEDURE IF EXISTS sp_get_player_inventory//
CREATE PROCEDURE sp_get_player_inventory(
    IN p_player_id INT UNSIGNED
)
BEGIN
    SELECT pi.item_id, i.item_name, i.item_type, i.effect_type,
           i.effect_value, pi.quantity, i.description
    FROM player_inventory pi
    JOIN item i ON pi.item_id = i.item_id
    WHERE pi.player_id = p_player_id;
END//


-- 4.5 给玩家添加物品
DROP PROCEDURE IF EXISTS sp_add_item//
CREATE PROCEDURE sp_add_item(
    IN p_player_id INT UNSIGNED,
    IN p_item_id   SMALLINT UNSIGNED,
    IN p_quantity  INT UNSIGNED
)
BEGIN
    INSERT INTO player_inventory (player_id, item_id, quantity)
    VALUES (p_player_id, p_item_id, p_quantity)
    ON DUPLICATE KEY UPDATE quantity = quantity + p_quantity;
END//


-- 4.6 使用物品(减少数量，返回效果)
DROP PROCEDURE IF EXISTS sp_use_item//
CREATE PROCEDURE sp_use_item(
    IN  p_player_id  INT UNSIGNED,
    IN  p_item_id    SMALLINT UNSIGNED,
    OUT p_effect_type VARCHAR(20),
    OUT p_effect_val  INT,
    OUT p_success     TINYINT
)
BEGIN
    DECLARE v_qty INT;
    DECLARE v_has TINYINT DEFAULT 0;

    -- 检查背包
    SELECT quantity INTO v_qty FROM player_inventory
    WHERE player_id = p_player_id AND item_id = p_item_id;

    IF v_qty IS NULL OR v_qty <= 0 THEN
        SET p_success = 0;
        SET p_effect_type = '';
        SET p_effect_val = 0;
    ELSE
        -- 获取道具效果
        SELECT effect_type, effect_value INTO p_effect_type, p_effect_val
        FROM item WHERE item_id = p_item_id;

        -- 减1
        UPDATE player_inventory SET quantity = quantity - 1
        WHERE player_id = p_player_id AND item_id = p_item_id;

        -- 清理0数量
        DELETE FROM player_inventory
        WHERE player_id = p_player_id AND item_id = p_item_id AND quantity <= 0;

        SET p_success = 1;
    END IF;
END//


-- 4.7 更新玩家属性(战斗后)
DROP PROCEDURE IF EXISTS sp_update_player_after_battle//
CREATE PROCEDURE sp_update_player_after_battle(
    IN p_player_id  INT UNSIGNED,
    IN p_won        TINYINT,
    IN p_exp_gain   INT UNSIGNED,
    IN p_coins_gain INT UNSIGNED,
    IN p_hp_change  INT             -- 正值回血，负值扣血
)
BEGIN
    UPDATE player
    SET exp = exp + p_exp_gain,
        jiangnan_coins = jiangnan_coins + p_coins_gain,
        current_hp = GREATEST(0, LEAST(max_hp, current_hp + p_hp_change))
    WHERE player_id = p_player_id;

    -- 检查升级 (每100经验升1级，10级=1学年)
    -- 升级逻辑可由游戏服务端自行计算
END//


-- 4.8 购买物品
DROP PROCEDURE IF EXISTS sp_buy_item//
CREATE PROCEDURE sp_buy_item(
    IN  p_player_id INT UNSIGNED,
    IN  p_shop_id   TINYINT UNSIGNED,
    IN  p_item_id   SMALLINT UNSIGNED,
    IN  p_quantity  INT UNSIGNED,
    OUT p_success   TINYINT,
    OUT p_msg       VARCHAR(100)
)
BEGIN
    DECLARE v_price      INT;
    DECLARE v_total_cost INT;
    DECLARE v_coins      INT;
    DECLARE v_stock      INT;
    DECLARE v_in_shop    TINYINT DEFAULT 0;

    -- 检查商品是否在商店
    SELECT COUNT(*) INTO v_in_shop FROM shop_item
    WHERE shop_id = p_shop_id AND item_id = p_item_id
      AND (stock = -1 OR stock >= p_quantity);

    IF v_in_shop = 0 THEN
        SET p_success = 0;
        SET p_msg = '商品不存在或库存不足';
    ELSE
        SELECT price INTO v_price FROM item WHERE item_id = p_item_id;
        SET v_total_cost = v_price * p_quantity;

        SELECT jiangnan_coins INTO v_coins FROM player WHERE player_id = p_player_id;

        IF v_coins < v_total_cost THEN
            SET p_success = 0;
            SET p_msg = CONCAT('江南币不足，需要', v_total_cost, '，当前有', v_coins);
        ELSE
            -- 扣钱
            UPDATE player SET jiangnan_coins = jiangnan_coins - v_total_cost
            WHERE player_id = p_player_id;

            -- 减库存
            UPDATE shop_item SET stock = stock - p_quantity
            WHERE shop_id = p_shop_id AND item_id = p_item_id AND stock > 0;

            -- 加入背包
            CALL sp_add_item(p_player_id, p_item_id, p_quantity);

            SET p_success = 1;
            SET p_msg = '购买成功';
        END IF;
    END IF;
END//


-- 4.9 检查并解锁成就
DROP PROCEDURE IF EXISTS sp_check_achievement//
CREATE PROCEDURE sp_check_achievement(
    IN p_player_id INT UNSIGNED
)
BEGIN
    DECLARE v_level       TINYINT;
    DECLARE v_year        TINYINT;
    DECLARE v_dorm        TINYINT;
    DECLARE v_boss_kills  INT;

    -- 读取玩家数据
    SELECT level, academic_year, dorm_level INTO v_level, v_year, v_dorm
    FROM player WHERE player_id = p_player_id;

    -- 统计击败大BOSS次数
    SELECT COUNT(*) INTO v_boss_kills FROM battle_log
    WHERE player_id = p_player_id AND player_won = 1
      AND opponent_id = 14;  -- 江小智

    -- 检查各成就并插入(IGNORE避免重复)
    IF v_boss_kills >= 10 THEN
        INSERT IGNORE INTO player_achievement (player_id, achievement_id) VALUES (p_player_id, 1);
    END IF;
    IF v_year >= 1 THEN
        INSERT IGNORE INTO player_achievement (player_id, achievement_id) VALUES (p_player_id, 2);
    END IF;
    IF v_year >= 3 THEN
        INSERT IGNORE INTO player_achievement (player_id, achievement_id) VALUES (p_player_id, 3);
    END IF;
    IF v_dorm >= 10 THEN
        INSERT IGNORE INTO player_achievement (player_id, achievement_id) VALUES (p_player_id, 4);
    END IF;
    IF v_level >= 10 THEN
        INSERT IGNORE INTO player_achievement (player_id, achievement_id) VALUES (p_player_id, 5);
    END IF;
    IF v_boss_kills >= 20 THEN
        INSERT IGNORE INTO player_achievement (player_id, achievement_id) VALUES (p_player_id, 6);
    END IF;
    IF v_year >= 2 THEN
        INSERT IGNORE INTO player_achievement (player_id, achievement_id) VALUES (p_player_id, 7);
    END IF;
    IF v_dorm >= 20 THEN
        INSERT IGNORE INTO player_achievement (player_id, achievement_id) VALUES (p_player_id, 8);
    END IF;
    IF v_level >= 20 THEN
        INSERT IGNORE INTO player_achievement (player_id, achievement_id) VALUES (p_player_id, 9);
    END IF;
    IF v_boss_kills >= 30 THEN
        INSERT IGNORE INTO player_achievement (player_id, achievement_id) VALUES (p_player_id, 10);
    END IF;
    IF v_year >= 3 THEN
        INSERT IGNORE INTO player_achievement (player_id, achievement_id) VALUES (p_player_id, 11);
    END IF;
    IF v_dorm >= 30 THEN
        INSERT IGNORE INTO player_achievement (player_id, achievement_id) VALUES (p_player_id, 12);
    END IF;
    IF v_level >= 30 THEN
        INSERT IGNORE INTO player_achievement (player_id, achievement_id) VALUES (p_player_id, 13);
    END IF;
END//


-- 4.10 获取已解锁成就
DROP PROCEDURE IF EXISTS sp_get_achievements//
CREATE PROCEDURE sp_get_achievements(
    IN p_player_id INT UNSIGNED
)
BEGIN
    SELECT a.achievement_id, a.title, a.description, pa.unlocked_at
    FROM player_achievement pa
    JOIN achievement a ON pa.achievement_id = a.achievement_id
    WHERE pa.player_id = p_player_id
    ORDER BY a.achievement_id;
END//


-- 4.11 接取任务
DROP PROCEDURE IF EXISTS sp_accept_quest//
CREATE PROCEDURE sp_accept_quest(
    IN  p_player_id INT UNSIGNED,
    IN  p_quest_id  SMALLINT UNSIGNED,
    OUT p_success   TINYINT,
    OUT p_msg       VARCHAR(200)
)
BEGIN
    DECLARE v_level       TINYINT;
    DECLARE v_prereq      SMALLINT;
    DECLARE v_prereq_ok   TINYINT DEFAULT 1;
    DECLARE v_already     INT DEFAULT 0;
    DECLARE v_is_repeat   TINYINT;
    DECLARE v_min_level   TINYINT;

    -- 获取玩家等级
    SELECT level INTO v_level FROM player WHERE player_id = p_player_id;

    -- 获取任务信息
    SELECT min_level, prerequisite_quest, is_repeatable
    INTO v_min_level, v_prereq, v_is_repeat
    FROM quest WHERE quest_id = p_quest_id;

    -- 检查等级
    IF v_level < v_min_level THEN
        SET p_success = 0;
        SET p_msg = CONCAT('等级不足，需要', v_min_level, '级，当前', v_level, '级');
    -- 检查前置任务
    ELSEIF v_prereq IS NOT NULL THEN
        SELECT COUNT(*) INTO v_prereq_ok FROM player_quest
        WHERE player_id = p_player_id AND quest_id = v_prereq AND status = '已领奖';
        IF v_prereq_ok = 0 THEN
            SET p_success = 0;
            SET p_msg = '前置任务未完成，请先完成前置任务';
        END IF;
    END IF;

    -- 前置检查通过
    IF v_prereq_ok = 1 AND v_level >= v_min_level THEN
        -- 不可重复的任务检查是否已接过
        IF v_is_repeat = 0 THEN
            SELECT COUNT(*) INTO v_already FROM player_quest
            WHERE player_id = p_player_id AND quest_id = p_quest_id AND status IN ('已领奖','已完成');
        ELSE
            SELECT COUNT(*) INTO v_already FROM player_quest
            WHERE player_id = p_player_id AND quest_id = p_quest_id AND status = '进行中';
        END IF;

        IF v_already > 0 AND v_is_repeat = 0 THEN
            SET p_success = 0;
            SET p_msg = '该任务已完成，不可重复接取';
        ELSEIF v_already > 0 AND v_is_repeat = 1 THEN
            SET p_success = 0;
            SET p_msg = '该任务正在进行中，请先完成当前进度';
        ELSE
            INSERT INTO player_quest (player_id, quest_id, status, current_progress)
            VALUES (p_player_id, p_quest_id, '进行中', 0);
            SET p_success = 1;
            SET p_msg = CONCAT('成功接取任务：', (SELECT quest_name FROM quest WHERE quest_id = p_quest_id));
        END IF;
    END IF;
END//


-- 4.12 查询玩家的任务列表(含任务详情)
DROP PROCEDURE IF EXISTS sp_get_player_quests//
CREATE PROCEDURE sp_get_player_quests(
    IN p_player_id INT UNSIGNED,
    IN p_status    VARCHAR(10)   -- NULL=全部, '进行中'/'已完成'/'已领奖'
)
BEGIN
    IF p_status IS NULL OR p_status = '' THEN
        SELECT pq.id, pq.quest_id, q.quest_name, q.quest_type, q.description,
               q.objective_type, q.objective_target, q.objective_count,
               pq.current_progress, pq.status,
               q.reward_coins, q.reward_exp, q.reward_item_id, q.reward_item_qty,
               pq.accepted_at, pq.completed_at
        FROM player_quest pq
        JOIN quest q ON pq.quest_id = q.quest_id
        WHERE pq.player_id = p_player_id
        ORDER BY pq.status ASC, pq.accepted_at DESC;
    ELSE
        SELECT pq.id, pq.quest_id, q.quest_name, q.quest_type, q.description,
               q.objective_type, q.objective_target, q.objective_count,
               pq.current_progress, pq.status,
               q.reward_coins, q.reward_exp, q.reward_item_id, q.reward_item_qty,
               pq.accepted_at, pq.completed_at
        FROM player_quest pq
        JOIN quest q ON pq.quest_id = q.quest_id
        WHERE pq.player_id = p_player_id AND pq.status = p_status
        ORDER BY pq.accepted_at DESC;
    END IF;
END//


-- 4.13 更新任务进度(由游戏逻辑触发)
DROP PROCEDURE IF EXISTS sp_update_quest_progress//
CREATE PROCEDURE sp_update_quest_progress(
    IN  p_player_id    INT UNSIGNED,
    IN  p_objective    VARCHAR(20),   -- 目标类型: defeat_npc/collect_item/reach_level/pass_exam/escape_count/use_item
    IN  p_target       INT UNSIGNED,  -- 目标ID(0=不限定)
    IN  p_increment    INT UNSIGNED,  -- 增加进度值
    OUT p_completed_count INT UNSIGNED -- 本次完成的任务数量
)
BEGIN
    DECLARE v_done INT DEFAULT 0;

    -- 更新匹配的进行中任务进度
    -- 条件：状态为进行中、目标类型匹配、目标ID匹配(或目标ID为0表示不限)
    UPDATE player_quest pq
    JOIN quest q ON pq.quest_id = q.quest_id
    SET pq.current_progress = pq.current_progress + p_increment
    WHERE pq.player_id = p_player_id
      AND pq.status = '进行中'
      AND q.objective_type = p_objective
      AND (q.objective_target = p_target OR q.objective_target = 0);

    -- 标记已达到目标的任务为"已完成"
    UPDATE player_quest pq
    JOIN quest q ON pq.quest_id = q.quest_id
    SET pq.status = '已完成', pq.completed_at = NOW()
    WHERE pq.player_id = p_player_id
      AND pq.status = '进行中'
      AND pq.current_progress >= q.objective_count;

    -- 统计本次完成数
    SELECT COUNT(*) INTO v_done FROM player_quest
    WHERE player_id = p_player_id AND status = '已完成'
      AND completed_at >= DATE_SUB(NOW(), INTERVAL 5 SECOND);

    SET p_completed_count = v_done;
END//


-- 4.14 领取任务奖励
DROP PROCEDURE IF EXISTS sp_claim_quest_reward//
CREATE PROCEDURE sp_claim_quest_reward(
    IN  p_player_id INT UNSIGNED,
    IN  p_quest_id  SMALLINT UNSIGNED,
    OUT p_success   TINYINT,
    OUT p_msg       VARCHAR(200)
)
BEGIN
    DECLARE v_status       VARCHAR(10);
    DECLARE v_coins        INT;
    DECLARE v_exp          INT;
    DECLARE v_item_id      SMALLINT;
    DECLARE v_item_qty     INT;

    -- 检查任务状态
    SELECT pq.status, q.reward_coins, q.reward_exp, q.reward_item_id, q.reward_item_qty
    INTO v_status, v_coins, v_exp, v_item_id, v_item_qty
    FROM player_quest pq
    JOIN quest q ON pq.quest_id = q.quest_id
    WHERE pq.player_id = p_player_id AND pq.quest_id = p_quest_id
    ORDER BY pq.id DESC LIMIT 1;

    IF v_status IS NULL THEN
        SET p_success = 0;
        SET p_msg = '未接取该任务';
    ELSEIF v_status = '已领奖' THEN
        SET p_success = 0;
        SET p_msg = '奖励已领取，不可重复领取';
    ELSEIF v_status = '进行中' THEN
        SET p_success = 0;
        SET p_msg = '任务尚未完成，请继续努力';
    ELSEIF v_status = '已完成' THEN
        -- 发放奖励
        UPDATE player SET jiangnan_coins = jiangnan_coins + v_coins,
                          exp = exp + v_exp
        WHERE player_id = p_player_id;

        -- 发放道具
        IF v_item_id IS NOT NULL THEN
            INSERT INTO player_inventory (player_id, item_id, quantity)
            VALUES (p_player_id, v_item_id, v_item_qty)
            ON DUPLICATE KEY UPDATE quantity = quantity + v_item_qty;
        END IF;

        -- 更新状态
        UPDATE player_quest SET status = '已领奖', rewarded_at = NOW()
        WHERE player_id = p_player_id AND quest_id = p_quest_id AND status = '已完成';

        SET p_success = 1;
        SET p_msg = CONCAT('领取成功！获得', v_coins, '江南币, ', v_exp, '经验');
    ELSE
        SET p_success = 0;
        SET p_msg = '任务状态异常';
    END IF;
END//


-- 4.15 放弃任务
DROP PROCEDURE IF EXISTS sp_abandon_quest//
CREATE PROCEDURE sp_abandon_quest(
    IN  p_player_id INT UNSIGNED,
    IN  p_quest_id  SMALLINT UNSIGNED,
    OUT p_success   TINYINT
)
BEGIN
    DECLARE v_cnt INT;

    SELECT COUNT(*) INTO v_cnt FROM player_quest
    WHERE player_id = p_player_id AND quest_id = p_quest_id AND status = '进行中';

    IF v_cnt > 0 THEN
        UPDATE player_quest SET status = '已放弃'
        WHERE player_id = p_player_id AND quest_id = p_quest_id AND status = '进行中';
        SET p_success = 1;
    ELSE
        SET p_success = 0;
    END IF;
END//


-- 4.16 查看可接取的任务（已过滤已完成的非重复任务）
DROP PROCEDURE IF EXISTS sp_get_available_quests//
CREATE PROCEDURE sp_get_available_quests(
    IN p_player_id INT UNSIGNED
)
BEGIN
    DECLARE v_level TINYINT;
    SELECT level INTO v_level FROM player WHERE player_id = p_player_id;

    SELECT q.quest_id, q.quest_name, q.quest_type, q.description,
           q.objective_type, q.objective_count,
           q.min_level, q.is_repeatable,
           q.reward_coins, q.reward_exp,
           IFNULL(i.item_name, '无') AS reward_item_name
    FROM quest q
    LEFT JOIN item i ON q.reward_item_id = i.item_id
    WHERE q.min_level <= v_level
      AND (
          q.is_repeatable = 1
          OR q.quest_id NOT IN (
              SELECT pq.quest_id FROM player_quest pq
              WHERE pq.player_id = p_player_id AND pq.status IN ('已完成','已领奖')
          )
      )
      AND (
          q.prerequisite_quest IS NULL
          OR q.prerequisite_quest IN (
              SELECT pq.quest_id FROM player_quest pq
              WHERE pq.player_id = p_player_id AND pq.status = '已领奖'
          )
      )
    ORDER BY q.quest_type ASC, q.quest_id ASC;
END//


-- 4.17 重置玩家（支持三种模式）
DROP PROCEDURE IF EXISTS sp_reset_player//
CREATE PROCEDURE sp_reset_player(
    IN  p_player_id   INT UNSIGNED,
    IN  p_reset_mode  VARCHAR(10),   -- 'FULL'全重置 / 'SOFT'软重置(保留等级物品) / 'QUEST'仅重置任务
    OUT p_success     TINYINT,
    OUT p_msg         VARCHAR(200)
)
BEGIN
    -- ★ 全重置：回到初始状态，所有数据清空
    IF p_reset_mode = 'FULL' THEN
        DELETE FROM player_inventory  WHERE player_id = p_player_id;
        DELETE FROM player_skill      WHERE player_id = p_player_id;
        DELETE FROM player_pet        WHERE player_id = p_player_id;
        DELETE FROM player_achievement WHERE player_id = p_player_id;
        DELETE FROM player_quest      WHERE player_id = p_player_id;
        DELETE FROM battle_log        WHERE player_id = p_player_id;

        UPDATE player SET
            level = 1, exp = 0, current_hp = 100, max_hp = 100,
            base_attack = 10, charm = 0, jiangnan_coins = 0,
            academic_year = 0, truancy_rate = 0.00,
            dorm_level = 1, dorm_exp = 0, current_title = NULL
        WHERE player_id = p_player_id;

        SET p_success = 1;
        SET p_msg = '已完成全重置，玩家回到初始状态';

    -- ★ 软重置：保留等级、道具、萌宠、成就，重置任务和战斗记录
    ELSEIF p_reset_mode = 'SOFT' THEN
        DELETE FROM player_quest WHERE player_id = p_player_id;
        DELETE FROM battle_log WHERE player_id = p_player_id;

        UPDATE player SET
            current_hp = max_hp, current_title = NULL
        WHERE player_id = p_player_id;

        SET p_success = 1;
        SET p_msg = '已完成软重置，保留了等级、道具、萌宠和成就';

    -- ★ 仅重置任务：清空所有任务进度，可重新接取
    ELSEIF p_reset_mode = 'QUEST' THEN
        DELETE FROM player_quest WHERE player_id = p_player_id;

        SET p_success = 1;
        SET p_msg = '已清空所有任务进度，可重新接取任务';

    ELSE
        SET p_success = 0;
        SET p_msg = CONCAT('无效的重置模式: ', p_reset_mode, '，可选: FULL/SOFT/QUEST');
    END IF;
END//


-- 4.18 获取重置选项说明(查询当前玩家数据状态)
DROP PROCEDURE IF EXISTS sp_get_player_summary//
CREATE PROCEDURE sp_get_player_summary(
    IN p_player_id INT UNSIGNED
)
BEGIN
    SELECT
        p.player_name,
        p.level,
        p.academic_year,
        p.jiangnan_coins,
        p.dorm_level,
        p.current_title,
        (SELECT COUNT(*) FROM player_inventory WHERE player_id = p_player_id) AS item_types,
        (SELECT COUNT(*) FROM player_skill WHERE player_id = p_player_id) AS skill_count,
        (SELECT COUNT(*) FROM player_pet WHERE player_id = p_player_id) AS pet_count,
        (SELECT COUNT(*) FROM player_achievement WHERE player_id = p_player_id) AS achievement_count,
        (SELECT COUNT(*) FROM player_quest WHERE player_id = p_player_id AND status = '进行中') AS active_quests,
        (SELECT COUNT(*) FROM player_quest WHERE player_id = p_player_id AND status = '已领奖') AS completed_quests,
        (SELECT COUNT(*) FROM battle_log WHERE player_id = p_player_id) AS battle_count
    FROM player p
    WHERE p.player_id = p_player_id;
END//

DELIMITER ;


-- ============================================================
-- 五、常用查询视图
-- ============================================================

-- 5.1 场景信息总览
DROP VIEW IF EXISTS v_scene_overview;
CREATE VIEW v_scene_overview AS
SELECT s.scene_id, s.scene_name, s.function_type, s.has_ai, s.description,
       COUNT(n.npc_id) AS npc_count,
       GROUP_CONCAT(DISTINCT n.npc_name ORDER BY n.npc_id SEPARATOR '、') AS npc_list
FROM scene s
LEFT JOIN npc n ON s.scene_id = n.scene_id
GROUP BY s.scene_id
ORDER BY s.scene_id;


-- 5.2 玩家背包详情
DROP VIEW IF EXISTS v_player_inventory_detail;
CREATE VIEW v_player_inventory_detail AS
SELECT p.player_id, p.player_name,
       i.item_id, i.item_name, i.item_type, i.effect_type,
       i.effect_value, pi.quantity,
       (i.effect_value * pi.quantity) AS total_effect
FROM player p
JOIN player_inventory pi ON p.player_id = pi.player_id
JOIN item i ON pi.item_id = i.item_id;


-- 5.3 技能总览
DROP VIEW IF EXISTS v_skill_overview;
CREATE VIEW v_skill_overview AS
SELECT attribute,
       MAX(CASE WHEN skill_type = '普攻' THEN skill_name END) AS basic_attack,
       MAX(CASE WHEN skill_type = '战技' THEN skill_name END) AS skill_attack,
       MAX(CASE WHEN skill_type = '大招' THEN skill_name END) AS ultimate
FROM skill
GROUP BY attribute;


-- 5.4 任务总览
DROP VIEW IF EXISTS v_quest_overview;
CREATE VIEW v_quest_overview AS
SELECT quest_type,
       COUNT(*) AS total_count,
       SUM(CASE WHEN is_repeatable = 1 THEN 1 ELSE 0 END) AS repeatable_count,
       SUM(CASE WHEN min_level <= 10 THEN 1 ELSE 0 END) AS early_quests,
       SUM(CASE WHEN min_level > 10 AND min_level <= 20 THEN 1 ELSE 0 END) AS mid_quests,
       SUM(CASE WHEN min_level > 20 THEN 1 ELSE 0 END) AS late_quests
FROM quest
GROUP BY quest_type
ORDER BY FIELD(quest_type, '主线','支线','日常','挑战');


-- 5.5 玩家任务进度详情
DROP VIEW IF EXISTS v_player_quest_detail;
CREATE VIEW v_player_quest_detail AS
SELECT p.player_id, p.player_name, p.level,
       q.quest_id, q.quest_name, q.quest_type,
       pq.status, pq.current_progress, q.objective_count,
       ROUND(pq.current_progress * 100.0 / q.objective_count, 1) AS progress_pct,
       q.reward_coins, q.reward_exp,
       pq.accepted_at, pq.completed_at
FROM player p
JOIN player_quest pq ON p.player_id = pq.player_id
JOIN quest q ON pq.quest_id = q.quest_id
ORDER BY p.player_id, pq.status ASC, pq.accepted_at DESC;


-- ============================================================
-- 完成 (版本: 1.1 — 新增任务系统与玩家重置)
-- ============================================================
