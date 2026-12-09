#pragma once
class Mission : public IGameObject
{
public:
	bool Start()override;
	void Update()override;
	void Render(RenderContext&rc)override;

public:
	enum class MissionType
	{
		/** 犬を捕まるミッション*/
		CatchDog,
	};

	/** ミッションの結果取得*/
	bool IsFinished() const
	{

	}
private:
	/** 種類ごとの初期設定*/

	/** 種類ごとの達成判定*/

private:
	MissionType m_type = MissionType::CatchDog;

	/** ミッションの制限時間*/
	float m_duration = 15.0f;
	/** 残り時間がこの値以下になったら失敗*/
	float m_deadline = 0.0f;
	/**成功時に加算するスコア*/
	float m_addScore = 0.0f;

	/** ミッションが終わったかどうかのフラグ*/
	bool m_isFinished = false;
	/** ミッションが成功したかどうかのフラグ*/
	bool m_isSuccess = false;

};

