////////////////////////////////////////////////////////////////////////////////
// Filename: MainMenuLevel.h
////////////////////////////////////////////////////////////////////////////////

#pragma once

#include "BaseLevel.h"
#include <memory>

class Text;
class GameObject;


class MainMenuLevel : public BaseLevel
{
public:
	MainMenuLevel(Game* game);
	~MainMenuLevel() override = default;

	void OnEnter() override;
	void OnExit() override;
	void Update(float deltaTime) override;
	void Render() override;

private:

	Game* m_game;
	std::unique_ptr<Text> m_textStartGame;
	std::unique_ptr<Text> m_textQuitGame;
	std::unique_ptr<GameObject> m_title;

	// --- UI State ---
	int m_selectedOption = 0; // 0 for Play, 1 for Exit
};

