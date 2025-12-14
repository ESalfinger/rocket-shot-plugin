#include "pch.h"
#include "RocketShotPlugin.h"
#include "serialib.h"

// Plugin Settings Window code here
std::string RocketShotPlugin::GetPluginName() {
	return "RocketShotPlugin";
}

// Render the plugin settings here
// This will show up in bakkesmod when the plugin is loaded at
//  f2 -> plugins -> RocketShotPlugin
void RocketShotPlugin::RenderSettings() {
	CVarWrapper enableCvar = cvarManager->getCvar("rsm_enabled");
	if (!enableCvar) { return; }
	bool enabled = enableCvar.getBoolValue();
	if (ImGui::Checkbox("Enable plugin", &enabled)) {
		enableCvar.setValue(enabled);
	}
	if (ImGui::IsItemHovered()) {
		ImGui::SetTooltip("Toggle RocketShot Plugin");
	}

	CVarWrapper drinkSizeCvar = cvarManager->getCvar("rsm_drink_size");
	float drinkSize = drinkSizeCvar.getFloatValue();

	if (ImGui::InputFloat("Drink size", &drinkSize))
	{
		drinkSizeCvar.setValue(drinkSize);
	}

	if (ImGui::Button("Refresh Devices"))
	{
		loadDevices();
	}

	CVarWrapper deviceBlue = cvarManager->getCvar("rsm_device_blue");
	CVarWrapper deviceOrange = cvarManager->getCvar("rsm_device_orange");

	int deviceBlueIndex = deviceBlue.getIntValue();
	int deviceOrangeIndex = deviceOrange.getIntValue();

	if (ImGui::Combo("Blue drink dispenser", &deviceBlueIndex, devices.data(), devices.size()))
	{
		deviceBlue.setValue(deviceBlueIndex);
	}
	ImGui::SameLine();
	if (ImGui::Button("Test blue device"))
	{
		goalScored(1);
	}

	if (ImGui::Combo("Orange drink dispenser", &deviceOrangeIndex, devices.data(), devices.size()))
	{
		deviceOrange.setValue(deviceOrangeIndex);
	}	
	ImGui::SameLine();
	if (ImGui::Button("Test orange device"))
	{
		goalScored(0);
	}
}



// Do ImGui rendering here
void RocketShotPlugin::Render()
{
	if (!ImGui::Begin(menuTitle_.c_str(), &isWindowOpen_, ImGuiWindowFlags_None))
	{
		// Early out if the window is collapsed, as an optimization.
		ImGui::End();
		return;
	}

	ImGui::End();

	if (!isWindowOpen_)
	{
		cvarManager->executeCommand("togglemenu " + GetMenuName());
	}
}

// Name of the menu that is used to toggle the window.
std::string RocketShotPlugin::GetMenuName()
{
	return "RocketShotPlugin";
}

// Title to give the menu
std::string RocketShotPlugin::GetMenuTitle()
{
	return menuTitle_;
}

// Don't call this yourself, BM will call this function with a pointer to the current ImGui context
void RocketShotPlugin::SetImGuiContext(uintptr_t ctx)
{
	ImGui::SetCurrentContext(reinterpret_cast<ImGuiContext*>(ctx));
}

// Should events such as mouse clicks/key inputs be blocked so they won't reach the game
bool RocketShotPlugin::ShouldBlockInput()
{
	return ImGui::GetIO().WantCaptureMouse || ImGui::GetIO().WantCaptureKeyboard;
}

// Return true if window should be interactive
bool RocketShotPlugin::IsActiveOverlay()
{
	return true;
}

// Called when window is opened
void RocketShotPlugin::OnOpen()
{
	isWindowOpen_ = true;
}

// Called when window is closed
void RocketShotPlugin::OnClose()
{
	isWindowOpen_ = false;
}
