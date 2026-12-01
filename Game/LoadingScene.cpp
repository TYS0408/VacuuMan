#include "stdafx.h"
#include "LoadingScene.h"
namespace
{
	const char* FILEPATH = "Assets/Sprite/GameScene/Black.dds";
	/** 画像の縦・横幅*/
	const float WIDTH = 1920.0f;
	const float HEIGHT = 1080.0f;
	const Vector3 POS = Vector3(0.0f, 0.0f, 0.0f);

	/** 掃除機GIfの連番ファイル*/
	const char* VACUUM_GIF_FILEPATH = "Assets/Gif/anim_%02d.dds";
	/** フレーム数*/
	constexpr int VACUUMAN_GIF_FRAME_COUNT = 29;
	/**1秒あたりのコマ数*/
	constexpr float VACUUMAN_GIF_FPS = 15.0f;
	/** GIFの大きさ*/
	constexpr float VACUUMAN_GIF_WIDTH = 350.0f;
	constexpr float VACUUMAN_GIF_HEIGHT = 400.0f;
	/** Gif画像の位置*/
	const Vector3 VACUUMAN_GIF_POS = Vector3(800.0f, -430.0f, 0.0f);
}


bool LoadingScene::Start()
{
	m_spriteRender.Init(FILEPATH, WIDTH, HEIGHT);
	m_spriteRender.SetPosition(POS);
	m_spriteRender.Update();

	/** 連番ファイルのパスを作る*/
	for (int i = 1; i <= VACUUMAN_GIF_FRAME_COUNT; i++)
	{
		/** 出来上がった文字列の書き込み先*/
		char buf[256];
		/** sprintf_sは書式に数字を埋め込んで、文字列を作る*/
		sprintf_s(buf, VACUUM_GIF_FILEPATH, i);
		m_vacuumGifPaths.push_back(buf);
	}
	m_vacuumAnimSpriteRender.Init(m_vacuumGifPaths, VACUUMAN_GIF_FRAME_COUNT,
		VACUUMAN_GIF_WIDTH, VACUUMAN_GIF_HEIGHT, VACUUMAN_GIF_FPS);
	m_vacuumAnimSpriteRender.SetPosition(VACUUMAN_GIF_POS);

	return true;
}

void LoadingScene::Update()
{
	/** Gif画像は常にループさせる*/
	m_vacuumAnimSpriteRender.Update();
	/** 終了した場合、リセットして再開する*/
	if (m_vacuumAnimSpriteRender.IsFinished())
	{
		m_vacuumAnimSpriteRender.Reset();
		m_vacuumAnimSpriteRender.Update();
	}
	m_spriteRender.Update();
}


void LoadingScene::Render(RenderContext& rc)
{
	/** 背景を先に描画*/
	m_spriteRender.Draw(rc);
	m_vacuumAnimSpriteRender.Draw(rc);
}