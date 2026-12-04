#pragma once
class LoadingScene;
class SoundManager;
class CountDown : public IGameObject
{
public:
	CountDown() {};
	~CountDown();

	bool Start()override;
	void Update()override;
	void Render(RenderContext& rc);
	/** カウントダウンが進行中かどうかを取得する関数*/
	bool GetIsCountDown()const
	{
		return m_isCountDown;
	}
	



private:
	/** カウントダウンの処理*/
	void InCountDown();

private:
	/** 表示する順番*/
	enum EnStep
	{
		enStep_Three,
		enStep_Two,
		enStep_One,
		enStep_Go,
		enStep_Num
	};
	/** 3,2,1,GOのスプライトレンダー*/
	SpriteRender m_sprites[enStep_Num];

	/** 残り時間(3秒　+ GO!の1秒)*/
	float m_countDownTime = 4.0f;
	/** ローディングシーン*/
	LoadingScene* m_loadingscene = nullptr;
	/** 現在表示中のステップ*/
	int m_step = 0;
	/** カウントダウンが進行中かどうかのフラグ*/
	bool m_isCountDown = true;
	/** サウンドマネージャー*/
	SoundManager* m_soundmanager = nullptr;
	/** サウンドソース*/
	SoundSource* m_countdownSE = nullptr;
	/** 前フレームのステップ*/
	int m_prevStep = -1;
	/** カウントダウンSEを一度だけ流すためのSE*/
	bool m_iscountDownSE = false;


};