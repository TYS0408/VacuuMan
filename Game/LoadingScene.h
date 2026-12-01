#pragma once
#include"AnimSpriteRender.h"
class LoadingScene : public IGameObject
{
public:
	LoadingScene() {};
	~LoadingScene() {};

	bool Start()override;
	void Update()override;
	void Render(RenderContext& rc)override;

private:
	/** 背景の黒い画像*/
	SpriteRender m_spriteRender;
	/** 右下の掃除機GIF*/
	AnimSpriteRender m_vacuumAnimSpriteRender;
	/** GIFの連番ファイルパス*/
	std::vector<std::string>m_vacuumGifPaths;
};

