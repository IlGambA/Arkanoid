////////////////////////////////////////////////////////////////////////////////
// Filename: GameLevel.h
////////////////////////////////////////////////////////////////////////////////

#pragma once

#include "BaseLevel.h"
#include <memory>

class Text;

class ScoreLevel : public BaseLevel
{

public:
	ScoreLevel(Game* game);
	~ScoreLevel() = default;

	void OnEnter() override;
	void OnExit() override;
	void Update(float deltaTime) override;
	void Render() override;

private:
	Game* m_game;
	std::unique_ptr<Text> m_textTotalScore;
	std::unique_ptr<Text> m_textRestartGame;
	std::unique_ptr<Text> m_textQuitGame;
	
	// --- UI State ---
	int m_selectedOption = 0; // 0 for Play, 1 for Exit

};

