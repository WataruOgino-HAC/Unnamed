#ifndef ASSETS_H_
#define ASSETS_H_

enum Octree
{
    Stage01_Field,
    Stage01_Collide,
};

enum Texture {
    Stage01_Skybox,

    PlayerHP_Field,
    PlayerHP_Gage,

    SoukouFont,
    LoadCircleTexture,
    IronWall,

    WeaponIcons,

    ButtonA,
    ButtonB,
    ButtonX,
    ButtonY,
    ButtonLB,
    ButtonRB,
    ButtonLT,
    ButtonRT,

    TESTTEXTURE
};

enum Mesh {
    Mesh_Player,
    Mesh_EnemySmall,
    Mesh_Dog,

    Mesh_Sword,
    Mesh_Spear,

    Mesh_Sphiere,

    Mesh_Goal,
};

enum EffectID
{
    Explosion_M,
    Explosion_L,
    Exclamation,
    Question,
    Slash2Red,
    Slash02white,
    Slash03,
    Aura02_Dark,
    Aura02_Yellow,
    DungeonSmoke,
    Buff01EndlessYellow,
    Buff01EndlessRed,
    Buff01EndlessBlue,
    MagicCircle,
    Hit01M,
    GroundShock,
    Spark02,
    Charge,
};

enum RenderTargetData {
    RtBaseScene,
};

enum ShaderData
{
    ShaderInstancing,
    ShaderFog,
};

enum BGMAssets {
    DefaultBGM,

    TitleBGM,
    PlayBGM,
};

enum SEAssets {
    HitSE,
    SE_ExplosionDeep,
    SE_ExplosionLarge,
    SE_ExplosionSmall,

    Swing01,
    Swing02,
    Swing03,
    Swing04,
    Swing05,
    Swing06,
    Swing07,
    Swing08,
    Swing09,

    Alarm,
};

#endif
