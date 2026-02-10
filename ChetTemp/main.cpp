
#include <Windows.h> 
#include <TLHelp32.h> 
#include <iostream> 
#include <string>
#include <cstddef>
#include "mem.h" 
#include "offsets.hpp"

void SimMouseclick()
{
	std::cout << "Click Function" << std::endl;


	INPUT input = { 0 }; 
	input.type = INPUT_MOUSE;

	input.mi.dwFlags = MOUSEEVENTF_LEFTDOWN;

	SendInput(1, &input, sizeof(INPUT));

	ZeroMemory(&input, sizeof(INPUT)); 
	input.type = INPUT_MOUSE;
	input.mi.dwFlags = MOUSEEVENTF_LEFTUP;
	SendInput(1, &input, sizeof(INPUT));

}

int main()
{
	const DWORD pid = memory::GetProcID(L"cs2.exe");
	if (pid == 0)
	{
		MessageBox(NULL, L"FAILED TO GET PROC ID",	L"Tutor", MB_OK);
			return 1;
	}


	const std::uintptr_t module_base = memory::GetModuleBaseAddress(pid, L"client.dll"); 
	if (module_base == 0)
	{
		MessageBox(NULL, L"Failed to get module base", L"Tutorial", MB_OK);
		return 1;
	}
	MessageBox(NULL, L"Attatchment successful", L"Tutorial", MB_OK);

	bool running = true;

	while (running)
	{
		if (GetAsyncKeyState(VK_RCONTROL))
		{
			running = false;
		}
		const auto localPlayerPawn = memory::Read<std::uintptr_t>(module_base + offsets::dwLocalPlayerPawn);
		if (!localPlayerPawn)
			std::cout << "Couldn't find localPlayerPawn" << std::endl;

		const auto entList = memory::Read<std::uintptr_t>(module_base + offsets::dwEntityList);
		if (!entList)
			std::cout << "Couldn't find entity List" << std::endl;

		int localTeam = memory::Read<int>(localPlayerPawn + offsets::m_iTeamNum);
		int crossID = memory::Read<int>(localPlayerPawn + offsets::m_iIDEntIndex);


		std::cout << "Loop Runnig" << std::endl;

		for (int i = 0; i < 64; i++)
		{
			if (crossID < 0 || !crossID)
				continue;

			uintptr_t listEntry = memory::Read<uintptr_t>(entList + (8 *(i & 0x7FFF) >> 9) + 16);
			if (!listEntry)
				continue;

			const auto entController = memory::Read<uintptr_t>(listEntry + 120 * (i & 0x1FF));
			if (!entController)
				continue;

			const auto entControllerPawn = memory::Read<uintptr_t>(entController + offsets::m_hPawn);
			if (!entControllerPawn)
				continue;


			const auto entPawn = memory::Read<uintptr_t>(listEntry + 120 *(entControllerPawn & 0x1FF));
			if (!entPawn)
				continue;

			int entTeam = memory::Read<int>(entPawn + offsets::m_iTeamNum);
			if (entTeam == localTeam)
				continue;

			int health = memory::Read<int>(entPawn + offsets::m_iHealth);
			if (health <= 0 || health > 100)
				continue;

			std::cout << " " << health << std::endl;


			SimMouseclick();
			Sleep(100);
		}

	}
	return 0;
}

