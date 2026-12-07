#include "stdafx.h"
#include "CountDown.h"
#include"SoundManager/SoundManager.h"
#include"GameScene/LoadingScene.h"
namespace
{
	/** ファイルパス*/
	const char* FILEPATH[] =
	{
		/** 「3」*/
		"Assets/Sprite/CountDown/CountDownNumber_Three.dds",
		/** 「2」*/
		"Assets/Sprite/CountDown/CountDownNumber_Two.dds",
		/** 「1」*/
		"Assets/Sprite/CountDown/CountDownNumber_One.dds",
		/** 「GO!」*/
		"Assets/Sprite/CountDown/CountDown_Word.dds",
	};

	/**数字の大きさ*/
	const float NUMBER_WIDTH = 500.0f;
	const float NUMBER_HEIGHT = 400.0f;
	/** GO!の大きさ*/
	const float GO_WIDTH = 600.0f;
	const float GO_HEIGHT = 300.0f;

	/** 数字・文字の位置*/
	const Vector3 POS = Vector3(-50.0f, 50.0f, 0.0f);
	/** 1ステップの演出*/
	/** 最初の20%で拡大→通常サイズ*/
	constexpr float POP_TIME = 0.2f;
	/** 出現時の拡大率*/
	constexpr float POP_SCALE = 1.5f;
	/** 70%を超えたらフェードアウト*/
	constexpr float FADE_START = 0.7f;
}

CountDown::~CountDown()
{
	
}


bool CountDown::Start()
{
	m_loadingscene = FindGO<LoadingScene>("loadingscene");
	m_soundManager = FindGO<SoundManager>("soundmanager");
	for (int i = 0; i < enStep_Num; i++)
	{
		/** GOの時はGO!の文字を出す*/
		if (i == enStep_Go)
		{
			m_sprites[i].Init(FILEPATH[i], GO_WIDTH, GO_HEIGHT);
		}
		/** それ以外は数字を表示*/
		else
		{
			m_sprites[i].Init(FILEPATH[i], NUMBER_WIDTH, NUMBER_HEIGHT);
		}
	}
	return true;
}


void CountDown::Update()
{
	/** カウントダウン中は処理を止める*/
	if (!m_isCountDown)
	{
		return;
	}


	/** LoadingSceneが存在している間はカウントダウンの処理を待つ*/
	if (m_loadingscene != nullptr && !m_loadingscene->IsFadeFinished())
	{
		return;
	}
	InCountDown();


}
void CountDown::InCountDown()
{
	m_countDownTime -= g_gameTime->GetFrameDeltaTime();
	/** カウントダウン終了*/
	if (m_countDownTime <= 0.0f)
	{
		m_isCountDown = false;
		return;
	}

	/** 経過時間から、今のステップ(0: 3, 1: 2, 2: 1, 3 : GO!)を求める*/
	const float elapsed = static_cast<float>(enStep_Num) - m_countDownTime;
	m_step = static_cast<int>(elapsed);
	if (m_step >= enStep_Num)
	{
		m_step = enStep_Go;
	}

	/** ステップが切り替わったらSEを鳴らす*/
	if (m_step != m_prevStep)
	{
		m_prevStep = m_step;
		/** SEは一回だけ鳴らす*/
		if (!m_iscountDownSE&&m_soundManager != nullptr)
		{
			m_countdownSE = m_soundManager->PlayingSE(enCountDownSE, false);
			m_iscountDownSE = true;
		}

	}

	/** 現在のステップ内の進行度*/
	const float progress = elapsed - static_cast<float>(m_step);

	/** スケール : 出現時に大きくして通常サイズまで縮ませる*/
	float scale = 1.0f;
	if (progress < POP_TIME)
	{
		scale = POP_SCALE - (POP_SCALE - 1.0f) * (progress / POP_TIME);
	}

	/** α値 : 後半でフェードアウト */
	float alpha = 1.0f;
	if (progress > FADE_START)
	{
		alpha = 1.0f - (progress - FADE_START) / (1.0f - FADE_START);
	}

	/** 表示中のスプライトだけ更新する */
	SpriteRender& sprite = m_sprites[m_step];
	sprite.SetScale(Vector3(scale, scale, 1.0f));
	sprite.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, alpha));
	sprite.SetPosition(POS);
	sprite.Update();
}

void CountDown::Render(RenderContext& rc)
{
	/** フェード中は描画も止める*/
	if (m_loadingscene !=nullptr&&!m_loadingscene->IsFadeFinished())
	{
		return;
	}
	if (m_isCountDown)
	{
		m_sprites[m_step].Draw(rc);
	}
}