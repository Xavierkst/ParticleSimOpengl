#include "InputHandler.h"

// allow for controls editting by user
InputHandler::InputHandler(GLFWwindow* win) {
	buttonW = std::make_unique<MoveCommand>(FORWARD);
	buttonA = std::make_unique<MoveCommand>(LEFT);
	buttonS = std::make_unique<MoveCommand>(BACKWARD);
	buttonD = std::make_unique<MoveCommand>(RIGHT);
	buttonE = std::make_unique<MoveCommand>(UP);
	buttonQ = std::make_unique<MoveCommand>(DOWN);
	buttonEsc   = std::make_unique<CloseWinCommand>(win);
	buttonSpace = std::make_unique<JumpCommand>();
	noButton    = std::make_unique<NoCommand>();
	mixVal = .0f;
	blinn = false;
}

void InputHandler::processInput(GLFWwindow* window, Camera& camActor, float deltaT, Particles& particles, Shader* shaderProg) {
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
		buttonEsc->execute(camActor, deltaT);
	}
	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
		buttonW->execute(camActor, deltaT);
	}
	if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
		buttonA->execute(camActor, deltaT);
	}
	if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
		buttonS->execute(camActor, deltaT);
	}
	if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
		buttonD->execute(camActor, deltaT);
	}
	if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS) {
		buttonE->execute(camActor, deltaT);
	}
	if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) {
		buttonQ->execute(camActor, deltaT);
	}
	if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) {
		buttonSpace->execute(camActor, deltaT);
	}
	if (glfwGetKey(window, GLFW_KEY_B) == GLFW_PRESS) {
		if (shaderProg) {
			blinn = true;
			shaderProg->use();
			shaderProg->setBool("blinn", blinn);
		}
	}
	if (glfwGetKey(window, GLFW_KEY_V) == GLFW_PRESS) {
		if (shaderProg) {
			blinn = false;
			shaderProg->use();
			shaderProg->setBool("blinn", blinn);
		}
	}

	if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) {
		if (shaderProg) {
			mixVal += .01f;
			if (mixVal > 1.0f)
				mixVal = 1.0f;
			shaderProg->use();
			shaderProg->setFloat("mixValue", mixVal);
		}
	}
	if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) {
		if (shaderProg) {
			mixVal -= .01f;
			if (mixVal < .0f)
				mixVal = .0f;
			shaderProg->use();
			shaderProg->setFloat("mixValue", mixVal);
		}
	}
	if (glfwGetKey(window, GLFW_KEY_P) == GLFW_PRESS) {
		particles.togglePause(true);
	}
	if (glfwGetKey(window, GLFW_KEY_O) == GLFW_PRESS) {
		particles.togglePause(false);
	}
}

InputHandler::~InputHandler() {
}
