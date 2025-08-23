////////////////////////////////////////////////////////////////////////////////
// Filename: GameLevel.h
////////////////////////////////////////////////////////////////////////////////

#pragma once

#include "BaseLevel.h"
#include <memory>
#include <vector>
#include <random>
#include <DirectXMath.h>
#include "../../Engine/Audio/AudioManager.h" 

class Text;
class QuadModel;
class CircleModel;
class GameObject;
class Paddle;
class Ball;
class Brick;
class ParticleSystem;
class BrickRenderer;


class GameLevel : public BaseLevel
{
public:
	GameLevel(Game* game);
	~GameLevel() override = default;

	void OnEnter() override;
	void OnExit() override;
	void Update(float deltaTime) override;
	void Render() override;

private:
	void RenderGameObject(GameObject* gameObject, const DirectX::XMMATRIX& viewMatrix, const DirectX::XMMATRIX& orthoMatrix);
	void RenderText(const std::unique_ptr<Text>& text, const DirectX::XMMATRIX& worldMatrix, const DirectX::XMMATRIX& viewMatrix, const DirectX::XMMATRIX& orthoMatrix);
	void HandleCollisions(float deltaTime);
	void HandleBallLaunch();
	void GenerateBricks(int rows, int cols);
	void ResetLevel();
	void NextLevel();

	Game* m_game;
	std::unique_ptr<Text> m_textStartGame;
	std::unique_ptr<Text> m_textGpuInfo;
	std::unique_ptr<Text> m_textBallLives;
	std::unique_ptr<Text> m_textTotalScore;

	std::unique_ptr<Paddle> m_paddle;
	std::unique_ptr<Ball> m_ball;
	std::unique_ptr<ParticleSystem> m_ballTrail;

	std::unique_ptr<BrickRenderer> m_brickRenderer;
	std::vector<std::unique_ptr<Brick>> m_bricks;

	std::mt19937 m_rng;

	int m_totalScore;
	int m_countBrickUnbrickable;
	float m_trailEmitTimer;
	ChannelId m_musicChannel;

};

