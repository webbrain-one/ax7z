#include <windows.h>

#include "DLLUtils.h"

static const TCHAR kRegSubKey[] = _T("Software\\7-Zip");

static bool GetPathFromRegistry(HKEY hKey, TCHAR *path, DWORD *size)
{
  HKEY hSubKey;
  if (RegOpenKeyEx(hKey, kRegSubKey, 0, KEY_READ, &hSubKey) != ERROR_SUCCESS)
    return false;
  bool result = false;
  if (RegQueryValueEx(hSubKey, _T("Path"), 0, 0, (LPBYTE)path, size) == ERROR_SUCCESS)
    result = true;
  RegCloseKey(hSubKey);
  return result;
}

HMODULE Load7zLibrary(const TCHAR *dllName)
{
  HMODULE hModule = 0;
  TCHAR path[MAX_PATH];
  DWORD size = MAX_PATH;

  // 1. Try path from HKCR
  if (GetPathFromRegistry(HKEY_CLASSES_ROOT, path, &size))
  {
    hModule = LoadLibraryEx(path, 0, LOAD_WITH_ALTERED_SEARCH_PATH);
  }

  // 2. Try path from HKLM
  if (!hModule)
  {
    size = MAX_PATH;
    if (GetPathFromRegistry(HKEY_LOCAL_MACHINE, path, &size))
      hModule = LoadLibraryEx(path, 0, LOAD_WITH_ALTERED_SEARCH_PATH);
  }

  // 3. Try filename only, excluding current directory from search path
  if (!hModule)
    hModule = LoadLibraryEx(dllName, 0, LOAD_WITH_ALTERED_SEARCH_PATH);

  return hModule;
}
