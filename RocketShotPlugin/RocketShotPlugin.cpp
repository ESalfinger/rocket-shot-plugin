#include "pch.h"
#include "RocketShotPlugin.h"
#include "serialib.h"

BAKKESMOD_PLUGIN(RocketShotPlugin, "Rocket League shot plugin", plugin_version, PERMISSION_ALL)

std::shared_ptr<CVarManagerWrapper> _globalCvarManager;
serialib device;

void RocketShotPlugin::onLoad()
{
	_globalCvarManager = cvarManager;

	loadDevices();

	gameWrapper->HookEventWithCallerPost<PlayerControllerWrapper>("Function TAGame.PlayerController_TA.NotifyGoalScored",
		[this](PlayerControllerWrapper caller, void* params, std::string eventname) {
			if (!caller)
			{
				LOG("No caller!");
				return;
			}

			CVarWrapper rsm_enabled = cvarManager->getCvar("rsm_enabled");
			CVarWrapper rsm_notified = cvarManager->getCvar("rsm_notified");

			if (rsm_enabled.IsNull() || !rsm_enabled.getBoolValue() || (!rsm_notified.IsNull() && static_cast<int>(std::chrono::duration_cast<std::chrono::seconds>(std::chrono::system_clock::now().time_since_epoch()).
				count()) == rsm_notified.getIntValue()))
			{
				return;
			}

			rsm_notified.setValue(static_cast<int>(std::chrono::duration_cast<std::chrono::seconds > (std::chrono::system_clock::now().time_since_epoch()).count()));
			NotifyGoalScoredParams* gParams = (NotifyGoalScoredParams*)params;

			goalScored(gParams->ScoredOnTeam);
		});

	//cvarManager->registerNotifier("my_aweseome_notifier", [&](std::vector<std::string> args) {
	//	cvarManager->log("Hello notifier!");
	//}, "", 0);

	cvarManager->registerCvar("rsm_enabled", "0", "Enable RocketShot plugin", true, true, 0, true, 1);
	cvarManager->registerCvar("rsm_device_blue", "0", "Set device for blue team", true, true, 0);
	cvarManager->registerCvar("rsm_device_orange", "0", "Set device for orange team", true, true, 0);
	cvarManager->registerCvar("rsm_notified", "0", "Notification sent", true, true, 0);
	cvarManager->registerCvar("rsm_drink_size", "2", "Drink size in cl", true, true, 0);
	//auto cvar2 = cvarManager->registerCvar("template_cvar2", "0", "just a example of a cvar with more settings", true, true, -10, true, 10 );

	//cvar.addOnValueChanged([this](std::string cvarName, CVarWrapper newCvar) {
	//	cvarManager->log("the cvar with name: " + cvarName + " changed");
	//	cvarManager->log("the new value is:" + newCvar.getStringValue());
	//});

	//cvar2.addOnValueChanged(std::bind(&RocketShotPlugin::YourPluginMethod, this, _1, _2));

	// enabled decleared in the header
	//enabled = std::make_shared<bool>(false);
	//cvarManager->registerCvar("TEMPLATE_Enabled", "0", "Enable the TEMPLATE plugin", true, true, 0, true, 1).bindTo(enabled);

	//cvarManager->registerNotifier("NOTIFIER", [this](std::vector<std::string> params){FUNCTION();}, "DESCRIPTION", PERMISSION_ALL);
	//cvarManager->registerCvar("CVAR", "DEFAULTVALUE", "DESCRIPTION", true, true, MINVAL, true, MAXVAL);//.bindTo(CVARVARIABLE);
	//gameWrapper->HookEvent("FUNCTIONNAME", std::bind(&TEMPLATE::FUNCTION, this));
	//gameWrapper->HookEventWithCallerPost<ActorWrapper>("FUNCTIONNAME", std::bind(&RocketShotPlugin::FUNCTION, this, _1, _2, _3));
	//gameWrapper->RegisterDrawable(bind(&TEMPLATE::Render, this, std::placeholders::_1));


	//gameWrapper->HookEvent("Function TAGame.Ball_TA.Explode", [this](std::string eventName) {
	//	cvarManager->log("Your hook got called and the ball went POOF");
	//});
	// You could also use std::bind here
	//gameWrapper->HookEvent("Function TAGame.Ball_TA.Explode", std::bind(&RocketShotPlugin::YourPluginMethod, this);
}

void RocketShotPlugin::onUnload()
{
}

void RocketShotPlugin::loadDevices() {
	devices.clear();
	char device_name[256];

	LOG("Loading devices");

	for (int i = 1; i < 99; i++)
	{
		// Prepare the port name (Windows)
		#if defined (_WIN32) || defined( _WIN64)
			sprintf(device_name, "\\\\.\\COM%d", i);
		#endif

		// Prepare the port name (Linux)
		#ifdef __linux__
			sprintf(device_name, "/dev/ttyACM%d", i - 1);
		#endif

		// try to connect to the deviceAb
		if (device.openDevice(device_name, 115200) == 1)
		{
			char* device_name_copy = new char[strlen(device_name) + 1];
			strcpy(device_name_copy, device_name);
			devices.push_back(device_name_copy);
			// Close the device before testing the next port
			device.closeDevice();
		}
	}

	LOG("{} devices found!", devices.size());
}

void RocketShotPlugin::goalScored(int team) {
	CVarWrapper deviceBlue = cvarManager->getCvar("rsm_device_blue");
	CVarWrapper deviceOrange = cvarManager->getCvar("rsm_device_orange");

	int deviceBlueIndex = deviceBlue.getIntValue();
	int deviceOrangeIndex = deviceOrange.getIntValue();

	if (team == 0)
	{
		LOG("Orange team scored!");
		notifyDevice(devices[deviceOrangeIndex]);
	}
	else if (team == 1) {
		LOG("Blue team scored!");
		notifyDevice(devices[deviceBlueIndex]);
	}
}

void RocketShotPlugin::notifyDevice(char* port) {
	// Connection to serial port
	char errorOpening = device.openDevice(port, 9600);


	// If connection fails, return the error code otherwise, display a success message
	if (errorOpening != 1) {
		LOG("Error connection to {}", port);
		return;
	}
	LOG("Successful connection to {}", port);

	CVarWrapper drinkSizeCvar = cvarManager->getCvar("rsm_drink_size");
	int duration = drinkSizeCvar.getFloatValue() * 3000;
	// Write the array on the serial device
	device.writeString(std::to_string(duration).c_str());
	LOG("Data sent to {}", port);

	device.closeDevice();
}