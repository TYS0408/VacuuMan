#pragma once
class Cage : public IGameObject
{
public:
	Cage() {};
	~Cage() {};

	bool Start()override;
	void Update()override;
	void Render(RenderContext& rc);
	/** ケージのゲッター*/
	const Vector3& GetPosition()const
	{
		return m_position;
	}
	/** 指定の位置がケージに格納できる範囲か*/
	bool IsInStoreRange(const Vector3& pos)const;
	/** 格納した犬を置く位置*/
	Vector3 GetStorePosition()const;
	/** Aボタンを出す位置(ケージの上)*/
	Vector3 GetButtonPosition()const;
private:
	ModelRender m_modelRender;
	PhysicsStaticObject m_physicsStaticObject;
	/** ポジション*/
	Vector3 m_position = Vector3::Zero;
};

