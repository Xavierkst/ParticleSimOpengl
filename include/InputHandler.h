#ifndef INPUT_HANDLER_H_
#define INPUT_HANDLER_H_ 

#include <vector>
#include <memory>

#include "glad/glad.h"
#include "Particles.h"
#include "Command.h"
#include "Shader.h"

class InputHandler {
public:
	InputHandler(GLFWwindow* win);
	void processInput(GLFWwindow* window, Camera& camActor, float deltaT, Particles& particles, Shader* shaderProg = nullptr);
	~InputHandler();
	bool blinn; // toggles blinn-phong shading
	// TODO: Add a function that manages re-mapping which button pertains to which action/command.

private:
	// allow for controls editting by user
	std::unique_ptr<Command> buttonW;
	std::unique_ptr<Command> buttonA;
	std::unique_ptr<Command> buttonS;
	std::unique_ptr<Command> buttonD;
	std::unique_ptr<Command> buttonE;
	std::unique_ptr<Command> buttonQ;
	std::unique_ptr<Command> buttonEsc;
	std::unique_ptr<Command> buttonSpace;
	std::unique_ptr<Command> noButton;

	float mixVal;
};
#endif