#include "stdafx.h"
#include "Cage.h"
namespace
{
	/** ファイルパス*/
	const char* FILEPATH = "Assets/modelData/Stage/Cage/Cage.tkm";
	/** 大きさ*/
	const Vector3 SCALE = Vector3(1.0f, 1.0f,1.0f);
	/** 位置*/
	const Vector3 POS = Vector3(480.0f, 0.0f, 200.0f);
	/** 格納できる距離*/
	constexpr float CAGE_IN_DUST = 150.0f;
	/** ケージ内での犬の位置*/
	const Vector3 CAGE_IN_OFFSET = Vector3(0.0f, 30.0f, 0.0f);
	/** Aボタンを出す高さ*/
	constexpr float CAGE_BUTTON_OFFSET_Y = 150.0f;
}
bool Cage::Start()
{
	/** ポジションを教える*/
	m_position = POS;
	m_modelRender.Init(FILEPATH);
	m_modelRender.SetPosition(m_position);
	m_modelRender.SetScale(SCALE);
	m_modelRender.Update();
	m_physicsStaticObject.CreateFromModel(
		m_modelRender.GetModel(),
		m_modelRender.GetModel().GetWorldMatrix()
	);

	return true;
}

void Cage::Update()
{
	m_modelRender.Update();
}

void Cage::Render(RenderContext& rc)
{
	m_modelRender.Draw(rc);
}

bool Cage::IsInStoreRange(const Vector3& pos)const
{
	/** ケージまでの距離*/
	Vector3 diff = m_position - pos;
	/** Y軸は考慮しない*/
	diff.y = 0.0f;
	/** 距離がCAGE_IN_DUST以下だったらtrueになる*/
	return diff.Length() <= CAGE_IN_DUST;
}

Vector3 Cage::GetStorePosition()const
{

	return m_position + CAGE_IN_OFFSET;
}
Vector3 Cage::GetButtonPosition()const
{
	Vector3 pos = m_position;
	pos.y += CAGE_BUTTON_OFFSET_Y;
	return pos;
}