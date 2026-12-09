#pragma once
class Cage : public IGameObject
{
public:
	Cage() {};
	~Cage() {};

	bool Start()override;
	void Update()override;
	void Render(RenderContext& rc);

	const Vector3& GetPosition()const
	{
		return m_position;
	}
private:
	ModelRender m_modelRender;
	PhysicsStaticObject m_physicsStaticObject;
	/** ポジション*/
	Vector3 m_position = Vector3::Zero;
};

