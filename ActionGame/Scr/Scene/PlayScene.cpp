#include "PlayScene.h"

#include<GSeffect.h>

#include<GSgame.h>
#include<format>

#include"GameManager.h"

#include"Assets.h"
#include"World/World.h"
#include"UI/Score.h"

#include"TextLoader/TextLoadManager.h"

#include"Camera/Camera.h"
#include"Camera/CameraRotateAround.h"
#include"Rendering/Field.h"
#include"Rendering/SimpleLight.h"
#include"UI/PlaySeceneUI.h"

#include"Actor/ActorSpawner.h"

#include"UI/SoukouMinchoText.h"

#include"Tween/Tween.h"

#include"Actor/Character/EnemyHyena.h"

PlayScene::PlayScene()
{
    name = "PlayScene";
}

void PlayScene::start()
{
    m_IsEnd = false;

    m_World.add_field(new Field{ Stage01_Field,Stage01_Collide,Stage01_Skybox });
    m_World.add_camera(new CameraRotateAround{ &m_World ,GSvector3::zero(),GSvector3::zero() });
    m_World.add_light(new SimpleLight{ &m_World });

    m_World.add_actor(new ActorSpawner{ &m_World,3.0f });

    m_World.add_UI(new Score{ GSvector2{880,20} });
    m_World.add_UI(new PlaySceneUI(ButtonX, ButtonY, ButtonB));

    m_Fog.Start();
    m_World.start();

    gsStopBGM();
    gsPlayBGM(PlayBGM);
    gsSetVolumeBGM(1.0f);

#ifndef _DEBUG
    m_EnableCount = false;
#else
    m_EnableCount = true;
#endif
}

void PlayScene::update(float delta_time)
{
    m_World.update(delta_time);

    m_Fog.Update(delta_time);

    if (m_World.find_actor("Player") == nullptr)
        m_GameManager->ChangeScene("ResultScene");

    if (m_Input.GetKeyTrigger(GKEY_B)) {
        m_EnableCount = !m_EnableCount;
    }
}

const SoukouMinchoText C_SOUKOU{ SoukouFont };

void PlayScene::draw() const
{
    gsBeginRenderTarget(RtBaseScene); {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        m_World.fowardDraw();

    }gsEndRenderTarget();
    m_Fog.Draw();

    m_World.backDraw();

    if (m_EnableCount) {
        int enemy_{ m_World.count_actor_with_tag("EnemyTag") };
        std::string text_{ std::format("Enemy:{:03d}",enemy_) };
        GSvector2 pos_{ 600,80 };
        C_SOUKOU.Draw2D(text_, &pos_);
    }
}

void PlayScene::end()
{
    Tween::Clear();
    m_World.clear();

    gsStopAllEffects();
}

void PlayScene::SceneEnd()
{
    m_IsEnd = true;
}

void PlayScene::load()
{
    m_World.load();

    m_Fog.Load(ShaderFog);

    const TextLoadManager csv_{ "Assets/AssetsPath.csv" };

    ExLoadSkinMesh(Mesh_Player, csv_.GetData("Player"));
    ExLoadSkinMesh(Mesh_EnemySmall, csv_.GetData("EnemySmall"));
    ExLoadSkinMesh(Mesh_Dog, csv_.GetData("EnemyDog"));

    ExLoadShader(ShaderInstancing, "Assets/Shader/skin_mesh_instanced");

    ExLoadMesh(Mesh_Sword, "Assets/Weapon/Sword.mshb");
    ExLoadMesh(Mesh_Spear, "Assets/Weapon/Spear.mshb");

    ExLoadMesh(Mesh_Sphiere, "Assets/Object/Sphiere/Sphiere.mshb");

    ExLoadMesh(Mesh_Goal, "Assets/Object/Goal.mshb");

#ifdef _DEBUG
    ExLoadOctree(Stage01_Collide, "Assets/Stage/Plane_Collider.oct");
    ExLoadOctree(Stage01_Field, "Assets/Stage/Plane_Field.oct");
#else
    ExLoadOctree(Stage01_Collide, "Assets/Stage/Desert2_Collider.oct");
    ExLoadOctree(Stage01_Field, "Assets/Stage/Desert2_Field.oct");
#endif
    ExLoadTexture(Stage01_Skybox, "Assets/Stage/Desert_Skybox.dds");

    ExLoadTexture(PlayerHP_Field, "Assets/UI/Player/HP_Role_bg.png");
    ExLoadTexture(PlayerHP_Gage, "Assets/UI/Player/HP_Role.png");

    ExLoadTexture(WeaponIcons, "Assets/UI/WeaponIcon.png");

    ExLoadTexture(ButtonLT, csv_.GetData("ButtonLT"));
    ExLoadTexture(ButtonRT, csv_.GetData("ButtonRT"));
    ExLoadTexture(ButtonA, csv_.GetData("ButtonA"));
    ExLoadTexture(ButtonX, csv_.GetData("ButtonX"));
    ExLoadTexture(ButtonY, csv_.GetData("ButtonY"));
    ExLoadTexture(ButtonB, csv_.GetData("ButtonB"));

    LoadEffect(Explosion_L, "Assets/Effect/Explosion/Explosion01_large.efkefc");
    LoadEffect(Explosion_M, "Assets/Effect/Explosion/Explosion01_medium.efkefc");

    LoadEffect(Exclamation, csv_.GetData("Exclamation"));
    LoadEffect(Question, csv_.GetData("Question"));
    LoadEffect(Slash2Red, csv_.GetData("Slash2Red"));
    LoadEffect(Slash02white, csv_.GetData("Slash02white"));
    LoadEffect(Slash03, csv_.GetData("Slash03"));
    LoadEffect(Aura02_Dark, csv_.GetData("Aura02Dark"));
    LoadEffect(Aura02_Yellow, csv_.GetData("Aura02Yellow"));
    LoadEffect(DungeonSmoke, csv_.GetData("DungeonSmoke"));
    LoadEffect(Buff01EndlessBlue, csv_.GetData("Buff01EndlessBlue"));
    LoadEffect(Buff01EndlessRed, csv_.GetData("Buff01EndlessRed"));
    LoadEffect(MagicCircle, csv_.GetData("MagicCircle"));
    LoadEffect(Hit01M, csv_.GetData("Hit01-m"));
    LoadEffect(GroundShock, csv_.GetData("GroundShock"));
    LoadEffect(Spark02, csv_.GetData("Spark02"));
    LoadEffect(Charge, csv_.GetData("Charge"));

    ExLoadSE(SE_ExplosionDeep, csv_.GetData("ExplotionDeep"), 4, GWAVE_DEFAULT);
    ExLoadSE(SE_ExplosionLarge, csv_.GetData("ExplotionLerge"), 4, GWAVE_DEFAULT);
    ExLoadSE(SE_ExplosionSmall, csv_.GetData("ExplotionSmall"), 4, GWAVE_DEFAULT);
    ExLoadSE(Alarm, csv_.GetData("Alarm"), 16, GWAVE_DEFAULT);

    {// SwingSE
        const GSuint se_{ Swing01 - 1 };
        std::string name_{ "Swing" };
        for (GSuint i = 1; i <= 9; ++i) {
            ExLoadSE(se_ + i, csv_.GetData(name_ + std::to_string(i)), 2, GWAVE_DEFAULT);
        }
    }
    LoadBGM(PlayBGM, "Assets/BGM/maou_bgm_cyber26.ogg", true);
}

void PlayScene::unload()
{
}
