#ifndef APP_H
#define APP_H

#include "cameraplayer.h"
#include "GLFW/glfw3.h"
#include "imgui_impl_glfw.h"
#include "terrainrenderer.h"
#include "framebuffercolour.h"
#include "vertexarrayscreenquad.h"
#include "shaders/shaderplane.h"
#include "shaders/shadergamma.h"
#include "shaders/shaderline.h"
#include "shaders/shadercircle.h"
#include "shaders/shaderbloomselector.h"
#include "shaders/shaderblur.h"
#include "shaders/shaderadd.h"
#include "interval.h"
#include <filesystem>
#include <memory>

class App {
public:
	App(int screenWidth, int screenHeight, GLFWwindow* window);
	void loop();

private:
	int mScreenWidth;
	int mScreenHeight;
	int mFPSFrameCount{ 0 };
	double mDisplayFPS{ 0 };
	bool mIsUIVisible{ true };
	Interval mFPSUpdateInterval{ 0.5 };
	CameraPlayer mCamera;
	float mDaysPerSecond{ 0 };
	std::unique_ptr<TerrainRenderer> mTerrainRendererPtr; // This class is big, so we allocate it on the heap
	TerrainRenderer& mTerrainRenderer;
	GLFWwindow* mWindow;
	ShaderPlane mPhysicsShader{ "assets/shaders/physics.vert", "assets/shaders/physics.frag" };
	ShaderGamma mGammaShader{ "assets/shaders/gamma.vert", "assets/shaders/gamma.frag" };
	ShaderLine mLineShader{ "assets/shaders/line.vert", "assets/shaders/line.frag" };
	ShaderCircle mCircleShader{ "assets/shaders/circle.vert", "assets/shaders/circle.frag" };
	ShaderBloomSelector mBloomSelectorShader{ "assets/shaders/bloomselector.vert", "assets/shaders/bloomselector.frag" };
	ShaderBlur mBlurShader{ "assets/shaders/blur.vert", "assets/shaders/blur.frag" };
	ShaderAdd mAddShader{ "assets/shaders/add.vert", "assets/shaders/add.frag" };
	std::filesystem::path mPhotoOutputPath{ "./photos/.png" };
	bool mIsTextBoxActive{ false };
	FramebufferColour mFramebufferA;
	FramebufferColour mFramebufferB;
	FramebufferColour mFramebufferC;
	VertexArrayScreenQuad mScreenQuad;
	bool mIsCursorHidden{ true };
	bool mShowPhysicsPlane{ false };
	glm::ivec2 mDebugFragPos{ -1, -1 };

	static void mousePositionCallback(GLFWwindow* window, double xPos, double yPos) {
		App& app{ *static_cast<App*>(glfwGetWindowUserPointer(window)) };
		app.mCamera.mouseCallback(window, xPos, yPos, app.mIsCursorHidden);
		ImGui_ImplGlfw_CursorPosCallback(window, xPos, yPos);
	}

	static void mouseClickCallback(GLFWwindow* window, int button, int action, int mods) {
		App& app{ *static_cast<App*>(glfwGetWindowUserPointer(window)) };
		double x, y;
		glfwGetCursorPos(window, &x, &y);
		app.mDebugFragPos = { (int)x, app.mScreenHeight - (int)y };
		ImGui_ImplGlfw_MouseButtonCallback(window, button, action, mods);
	}

	static void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods) {
		App& app{ *static_cast<App*>(glfwGetWindowUserPointer(window)) };

		if (!app.mIsTextBoxActive) {
			if (key == GLFW_KEY_R && action == GLFW_PRESS) {
				if (app.mIsCursorHidden)
					glfwSetInputMode(app.mWindow, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
				else
					glfwSetInputMode(app.mWindow, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
				app.mIsCursorHidden = !app.mIsCursorHidden;
			}

			if (key == GLFW_KEY_H && action == GLFW_PRESS) {
				app.mIsUIVisible = !app.mIsUIVisible;
			}

			if (key == GLFW_KEY_F && action == GLFW_PRESS) {
				app.mCamera.toggleFreecam();
			}
		}

		ImGui_ImplGlfw_KeyCallback(window, key, scancode, action, mods);
	}
	void handleInput();
};

#endif