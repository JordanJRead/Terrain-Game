#include "app.h"
#include <vector>
#include "vertexarray.h"
#include <iostream>
#include "imgui/imgui.h"
#include "imgui/imgui_impl_glfw.h"
#include "imgui/imgui_impl_opengl3.h"
#include <array>
#include "glm/glm.hpp"
#include "planephysics.h"
#include "planegpu.h"
#include "openglbuffer.h"
#include "scopeddebuggroup.h"
#include "imgui/imgui_stdlib.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stbimage/stb_image_write.h"

App::App(int screenWidth, int screenHeight, GLFWwindow* window)
	: mCamera{ screenWidth, screenHeight, {0, 20, 0} } // x = 2883548 for farlands
	, mWindow{ window }
	, mScreenWidth{ screenWidth }
	, mScreenHeight{ screenHeight }
	, mTerrainRendererPtr{ std::make_unique<TerrainRenderer>(screenWidth, screenHeight, mCamera.getPosition()) }
	, mTerrainRenderer{ *mTerrainRendererPtr }
	, mFramebufferA{ 1, screenWidth, screenHeight, GL_RGBA32F }
	, mFramebufferB{ 1, screenWidth, screenHeight, GL_RGBA32F }
	, mFramebufferC{ 1, screenWidth, screenHeight, GL_RGBA32F }
{
	glfwSetWindowUserPointer(mWindow, this);
	glfwSetCursorPosCallback(mWindow, mousePositionCallback);
	glfwSetMouseButtonCallback(mWindow, mouseClickCallback);
	glfwSetKeyCallback(mWindow, keyCallback);
	glfwSetInputMode(mWindow, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
	glEnable(GL_MULTISAMPLE);
	glViewport(0, 0, screenWidth, screenHeight);
	glPointSize(5);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glEnable(GL_DEPTH_TEST);
	//glEnable(GL_CULL_FACE);
	//glFrontFace(GL_CW);
}

void App::handleInput() {
	if (glfwGetKey(mWindow, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
		glfwSetWindowShouldClose(mWindow, 1);
	}
}

void App::loop() {
	double deltaTime{ 0 };
	double prevFrame{ glfwGetTime() };

	bool wireModeGUI{ false };
	bool displayGridGUI{ true };

	glfwSwapInterval(0);

	double startTime{ glfwGetTime() };

	while (!glfwWindowShouldClose(mWindow)) {

		deltaTime = glfwGetTime() - prevFrame;
		prevFrame = glfwGetTime();
		mTerrainRenderer.mDayTime += deltaTime * mDaysPerSecond;

		//-385 1703 - cool thing
		// Physics
		PlanePhysics physicsPlane{ 30, mCamera.getPosition(), 10, mTerrainRenderer.getTerrainParams(), mTerrainRenderer.getTerrainScale() };

		/// Input
		handleInput();
		mCamera.move(mWindow, (float)deltaTime, physicsPlane, !mIsTextBoxActive);

		/// Rendering
		mFramebufferA.clear({ 0.5f, 0.5f, 0.5f, 1 }, GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		mFramebufferB.clear({ 0.5f, 0.5f, 0.5f, 1 }, GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		mFramebufferC.clear({ 0.5f, 0.5f, 0.5f, 1 }, GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		// UI
		ImGui_ImplOpenGL3_NewFrame();
		ImGui_ImplGlfw_NewFrame();
		ImGui::NewFrame();
		mTerrainRenderer.updateAndRenderUI(mCamera.getPosition(), mIsUIVisible);

		if (mIsUIVisible) {
			mFPSFrameCount++;
			ImGui::Begin("Physics plane");
			ImGui::Checkbox("Show", &mShowPhysicsPlane);
			ImGui::End();

			ImGui::Begin("FPS");
			ImGui::Text(std::to_string((int)mDisplayFPS).c_str());
			ImGui::End();

			ImGui::Begin("Auto Time");
			ImGui::DragFloat("Days per second", &mDaysPerSecond, 0.001f, 0);
			ImGui::End();

			if (mFPSUpdateInterval.update(deltaTime)) {
				mDisplayFPS = mFPSFrameCount / mFPSUpdateInterval.getPeriod();
				mFPSFrameCount = 0;
			}
		}
		else {
			mFPSFrameCount = 0;
		}

		// Terrain
		mTerrainRenderer.render(mCamera, (float)glfwGetTime(), mFramebufferA, mDebugFragPos);
		if (mDebugFragPos != glm::ivec2{ -1, -1 }) {
			mDebugFragPos = glm::ivec2{ -1, -1 };
		}

		// Gamma
		glBindFramebuffer(GL_FRAMEBUFFER, 0);
		glViewport(0, 0, mScreenWidth, mScreenHeight);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		{
			ScopedDebugGroup d{ "bloom" };
			mBloomSelectorShader.render(&mFramebufferB, mScreenQuad, mFramebufferA.getColourTex(0));

			mBlurShader.render(&mFramebufferC, mScreenQuad, mFramebufferB.getColourTex(0), true, mTerrainRenderer.mBloomBlurStandardDeviation);
			mBlurShader.render(&mFramebufferB, mScreenQuad, mFramebufferC.getColourTex(0), false, mTerrainRenderer.mBloomBlurStandardDeviation);

			mAddShader.render(&mFramebufferC, mScreenQuad, mFramebufferA.getColourTex(0), mFramebufferB.getColourTex(0), 1, 1);
		}

		{
			ScopedDebugGroup d{ "gamma and stuff" };
			mGammaShader.render(nullptr, mScreenQuad, mFramebufferC.getColourTex(0), mTerrainRenderer.getDeferredRenderer().getNoise());
		}

		// Debug physics plane
		if (mShowPhysicsPlane) {
			PlaneGPU gpuPlane{ physicsPlane };
			mPhysicsShader.render(nullptr, gpuPlane);
		}

		if (mIsUIVisible) {
			ImGui::Begin("Photo Capture");

			std::string fileName{ mPhotoOutputPath.filename().string() };
			ImGui::InputText("Output file name", &fileName);
			mIsTextBoxActive = ImGui::IsItemActive();

			// Force .png
			if (fileName.size() < 4 || fileName.substr(fileName.size() - 4, 4) != ".png") {
				fileName.append(".png");
			}

			mPhotoOutputPath.replace_filename(fileName);

			ImGui::End();
		}

		ImGui::Render();
		ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

		// Print
		if (!mIsTextBoxActive && glfwGetKey(mWindow, GLFW_KEY_P) == GLFW_PRESS) {
			// Read data
			glBindFramebuffer(GL_FRAMEBUFFER, 0);
			glReadBuffer(GL_BACK);
			glPixelStorei(GL_PACK_ALIGNMENT, 1);
			std::vector<uint8_t> data(mScreenWidth * mScreenHeight * 3);
			glReadPixels(0, 0, mScreenWidth, mScreenHeight, GL_RGB, GL_UNSIGNED_BYTE, &(data[0]));

			// Force valid / unique file name
			if (mPhotoOutputPath.filename().string().size() == 4) {
				mPhotoOutputPath.replace_filename("_" + mPhotoOutputPath.filename().string());
			}
			while (std::filesystem::is_regular_file(mPhotoOutputPath)) {
				mPhotoOutputPath.replace_filename(mPhotoOutputPath.stem().string() + "_copy" + mPhotoOutputPath.extension().string());
			}

			// Write
			stbi_flip_vertically_on_write(1);
			stbi_write_png(mPhotoOutputPath.string().data(), mScreenWidth, mScreenHeight, 3, &(data[0]), 3 * mScreenWidth);
		}

		glfwSwapBuffers(mWindow);
		glfwPollEvents();
	}
	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplGlfw_Shutdown();
	ImGui::DestroyContext();
	glfwTerminate();
}