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