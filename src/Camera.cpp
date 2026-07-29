#include "Camera.h"

// Takes current m_yaw and m_pitch angles and converts it to a cam front/cam dir vector
void Camera::updateCameraVectors() {
	glm::vec3 dir;
	dir.x = glm::cos(glm::radians(m_yaw)) * glm::cos(glm::radians(m_pitch));
	dir.y = glm::sin(glm::radians(m_pitch));
	dir.z = glm::sin(glm::radians(m_yaw)) * glm::cos(glm::radians(m_pitch));
	setFront(glm::normalize(dir));
	m_camRight = glm::normalize(glm::cross(m_camFront, m_worldUp));
	m_camUp = glm::normalize(glm::cross(m_camRight, m_camFront));
}

Camera::Camera(glm::vec3 pos, glm::vec3 target, glm::vec3 up, float y, float p, float nPlane, float fPlane, int width, int height) :
	m_camPos(pos), m_camFront(target), m_camUp(up), m_worldUp(glm::vec3(.0f, 1.0f, .0f)), m_gravity(-9.8f), m_fov(45.0f), m_pitch(p), m_yaw(y), m_grounded(true) {
	m_nearPlane = nPlane;
	m_farPlane = fPlane;
	m_scrWidth = width;
	m_scrHeight = height;
	updateCameraVectors();
	m_MatProj = glm::perspective(getFov(), (float)m_scrWidth / (float)m_scrHeight, m_nearPlane, m_farPlane);
}

void Camera::ProcessKeyboard(const CameraMovement dir, const float deltaTime) {
	glm::vec3 camRight(glm::normalize(glm::cross(getFront(), getUp())));
	m_velo = SPEED * deltaTime;
	switch (dir) {
	case FORWARD:
		setPos(getPos() + (m_velo * glm::vec3(getFront())));
		break;
	case BACKWARD:
		setPos(getPos() - (m_velo * glm::vec3(getFront())));
		break;
	case LEFT:
		setPos(getPos() - (m_velo * glm::vec3(m_camRight)));
		break;
	case RIGHT:
		setPos(getPos() + (m_velo * glm::vec3(m_camRight)));
		break;
	case UP:
		setPos(getPos() + (m_velo * glm::vec3(.0f, 1.0f, .0f)));
		break;
	case DOWN:
		setPos(getPos() - (m_velo * glm::vec3(.0, 1.0f, 0.0f)));
		break;
	case JUMP: {
		m_veloY = SPEED;
		m_grounded = false;
		break;
	}
	default:
		break;
	}
}

void Camera::ProcessMouseMovement(const float dx, const float dy, const GLboolean constrainPitch) {
	m_yaw = m_yaw + dx;
	m_pitch = m_pitch + dy;

	if (constrainPitch) {
		if (m_pitch > 89.0f) {
			m_pitch = 89.0f;
		}
		if (m_pitch < -89.0f) {
			m_pitch = -89.0f;
		}
	}

	updateCameraVectors();
}

void Camera::ProcessMouseScroll(const float yoffset) {
	setFov(getFov() - float(yoffset));

	if (getFov() > 45.0f) {
		setFov(45.0f);
	}
	if (getFov() < 1.0f) {
		setFov(1.0f);
	}
}

void Camera::applyGravity(const float& deltaT) {
	if (!m_grounded) {
		glm::vec3 newPos = getPos() + m_veloY * deltaT * m_worldUp;
		m_veloY += m_gravity * deltaT;
		// clamp new position to never go below ground plane + set vertical m_velo back to 0
		if (newPos.y <= .0f) {
			newPos.y = .0f;
			m_veloY = .0f;
			m_grounded = true;
		}
		setPos(newPos);
	}
}

bool Camera::isGrounded() const { return m_grounded; }

glm::mat4 Camera::getViewMatrix() const {
	return glm::lookAt(getPos(), getPos() + getFront(), getUp());
}

glm::mat4 Camera::getProjMatrix() const {
	return m_MatProj;
}

glm::mat4 Camera::getViewProjMatrix() const {
	return getProjMatrix() * getViewMatrix();
}

glm::vec3 Camera::getPos() const {
	return m_camPos;
}

glm::vec3 Camera::getFront() const {
	return m_camFront;
}

glm::vec3 Camera::getUp() const {
	return m_camUp;
}

float Camera::getFov() const {
	return m_fov;
}

float Camera::getYaw() const
{
	return m_yaw;
}

float Camera::getPitch() const
{
	return m_pitch;
}

void Camera::setFov(const float fv) {
	m_fov = fv;
}

void Camera::setPos(const glm::vec3 pos) {
	m_camPos = pos;
}

void Camera::setFront(const glm::vec3 target) {
	m_camFront = target;
}

void Camera::setUp(const glm::vec3 up) {
	m_camUp = up;
}

void Camera::setYaw(const float y) {
	m_yaw = y;
}

void Camera::setPitch(const float p) {
	m_pitch = p;
}
