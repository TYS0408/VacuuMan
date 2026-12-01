#include "k2EnginePreCompile.h"
#include "AnimSpriteRender.h"

namespace nsK2Engine
{
	void AnimSpriteRender::Init(
		/** 関数内で書き換えない:文字列の配列 コピーせずに元の物を参照 引数の名前*/
		const::std::vector<std::string>& filePathList,

		int frameCount, float w, float h, float fps)
	{
		/** 引数の数値を他の関数でも使うため変数に保存しておく*/
		m_frameCount = frameCount;
		m_fps = fps;
		/** 一コマを表示する時間*/
		m_frameInterval = 1.0f / fps;
		m_width = w;
		m_height = h;
		/** 画像一枚分を配列に入れて、それを枚数分繰り返す*/
		for (int i = 0; i < frameCount; i++)
		{
			/** 新しくスプライトレンダーを作って持ち主が消えたら自動で消える「make_unique」関数を使う*/
			/** これを使うことでautoでunique_ptrを作って自動で消えるようになる。*/
			auto sprite = std::make_unique<SpriteRender>();
			/** c_strでstd;;stringをconst char*に変換している */
			/** 画像の透明な部分を透明として扱うためにTrans(半透明合成)する*/
			sprite->Init(filePathList[i].c_str(), w, h, AlphaBlendMode_Trans);
			/** gif画像をループさせるために配列のm_spritesに保管する*/
			m_sprites.push_back(std::move(sprite));
		}
	}

	void AnimSpriteRender::PrepareFrameCount(int frameCount, float w, float h, float fps)
	{

		m_frameCount = frameCount;
		m_fps = fps;
		m_frameInterval = 1.0f / fps;
		m_width = w;
		m_height = h;
		/** 再生されているGif画像のリセット*/
		m_currentFrame = 0;
		m_timer = 0.0f;
		/** 前回の画像が残らないようにリセットするために空にする*/
		m_sprites.clear();
		/** 配列の置き場所だけ先に確保する*/
		m_sprites.reserve(frameCount);
	}

	void AnimSpriteRender::AddFrame(const std::string& filePath)
	{
		/** 既にフレームがいっぱいの場合は追加しない */
		if (static_cast<int>(m_sprites.size()) >= m_frameCount)
		{
			return;
		}
		auto sprite = std::make_unique<SpriteRender>();
		sprite->Init(filePath.c_str(), m_width, m_height, AlphaBlendMode_Trans);
		sprite->SetPosition(m_position);
		sprite->SetScale(m_scale);
		sprite->Update();
		m_sprites.push_back(std::move(sprite));

	}

	void AnimSpriteRender::Reset()
	{
		m_currentFrame = 0;
		m_timer = 0.0f;
		m_isFinished = false;
	}

	void AnimSpriteRender::SetPosition(const Vector3& pos)
	{
		m_position = pos;
	}

	void AnimSpriteRender::SetScale(const Vector3& scale)
	{
		m_scale = scale;
	}

	void AnimSpriteRender::Update()
	{
		/** スプライトが初期化されていない場合は何もしない*/
		if (m_sprites.empty())
		{
			return;
		}
		/**今ロードが終わっている枚数*/
		const int loadedCount = static_cast<int>(m_sprites.size());
		/** 全部ロードしたかどうか*/
		const bool isFullyLoaded = (loadedCount >= m_frameCount);

		if (!m_isFinished)
		{
			m_timer += g_gameTime->GetFrameDeltaTime();

			/** 実際に止めたい対象フレーム(最終フレームより手前) */
			const int targetStopFrame =
				(m_frameCount - 1 - m_finishFrameOffset < 0)
				? 0
				: (m_frameCount - 1 - m_finishFrameOffset);

			while (m_timer >= m_frameInterval)
			{
				m_timer -= m_frameInterval;
				m_currentFrame++;

				if (isFullyLoaded && m_currentFrame >= targetStopFrame)
				{
					m_currentFrame = targetStopFrame;
					m_isFinished = true;
					m_timer = 0.0f;
					break;
				}

				m_currentFrame %= loadedCount;
			}
		}

		/** 現在表示するフレームの座標を必ず反映させる */
		if (m_currentFrame < loadedCount)
		{
			m_sprites[m_currentFrame]->SetPosition(m_position);
			m_sprites[m_currentFrame]->SetScale(m_scale);
			m_sprites[m_currentFrame]->Update();
		}
	}

	void AnimSpriteRender::Draw(RenderContext& rc)
	{
		/** 画像が一枚もなかったら描画しない*/
		if (m_sprites.empty())
		{
			return;
		}

		/** 今のコマ番号を、ロード済みの範囲に収める*/
		int drawIndex = m_currentFrame;
		if (drawIndex >= static_cast<int>(m_sprites.size()))
		{
			drawIndex = static_cast<int>(m_sprites.size()) - 1;
		}

		/** 25枚のうち、今のコマ1枚だけ描画する*/
		m_sprites[drawIndex]->Draw(rc);
	}
}