#pragma once
#include"AnimSpriteRender.h"
class Game;
class Pause;
class SoundManager;
class LoadingScene : public IGameObject
{
public:
	LoadingScene() {};
	~LoadingScene() {};

	bool Start()override;
	void Update()override;
	void Render(RenderContext& rc)override;
	/** フェードが終わったかどうかを取得する関数*/
	bool IsFadeFinished()const
	{
		return m_isFadefinish;
	}

private:
	/** 背景の黒い画像*/
	SpriteRender m_spriteRender;
	/** 右下の掃除機GIF*/
	AnimSpriteRender m_vacuumAnimSpriteRender;
	/** GIFの連番ファイルパス*/
	std::vector<std::string>m_vacuumGifPaths;
	Game* m_game = nullptr;

	SoundManager* m_soundmanager = nullptr;

	SoundSource* m_LoadingBGM = nullptr;
	/** ロード画面が終わったかどうかのフラグ*/
	bool m_isLoadingEnd = false;
	/** ロード画面を表示する時間*/
	float m_elapsedTime = 0.0f;
	/** フェードのアルファ(0〜1)*/
	float m_fadeAlpha = 1.0f;
	/** フェードしているかどうか*/
	bool m_isFadeIn = false;
	/** フェードが終わったかどうか*/
	bool m_isFadefinish = false;
};

