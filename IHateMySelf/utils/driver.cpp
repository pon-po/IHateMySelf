#include "driver.h"

bool Driver::inject(LPCWSTR processName) {
	PROCESSENTRY32 pe;
	pe.dwSize = sizeof(pe);
	HANDLE tool = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, pid);
	if (tool == INVALID_HANDLE_VALUE)
		return false;

	if (!Process32First(tool, &pe))
		return false;

	do
	{
		if (wcscmp(pe.szExeFile, processName) == 0) {
			pid = pe.th32ProcessID;
			break;
		}
	} while (Process32Next(tool, &pe));
	CloseHandle(tool);
	MODULEENTRY32 me;
	me.dwSize = sizeof(me);
	HANDLE tool1 = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE, pid);
	if (tool1 == INVALID_HANDLE_VALUE)
		return false;
	if (!Module32First(tool1, &me))
		return false;
	do
	{
		if (wcscmp(me.szModule, L"GameAssembly.dll") == 0) {
			global.gameAssembly = (uintptr_t)me.modBaseAddr;
			break;
		}
	} while (Module32Next(tool1, &me));
	CloseHandle(tool1);
	hProcess = OpenProcess(PROCESS_VM_READ | PROCESS_VM_WRITE | PROCESS_VM_OPERATION, FALSE, pid);
	if (!hProcess || hProcess == INVALID_HANDLE_VALUE) return false;
	return true;
}