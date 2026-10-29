/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 100010b4 thunk_FUN_100015a0
 * Signature and identifiers may be inferred. Body: 100010b4-100010b8
 * Decompiler message: 
 */

void __cdecl thunk_FUN_100015a0(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  if (DAT_10025d10 != 0) {
    GetWindowRect(*(HWND *)(DAT_100de130 + 4),(LPRECT)&DAT_10022cb0);
    GetClientRect(*(HWND *)(DAT_100de130 + 4),(LPRECT)&DAT_10025c98);
    GetClientRect(*(HWND *)(DAT_100de130 + 4),(LPRECT)&DAT_10025c88);
    ClientToScreen(*(HWND *)(DAT_100de130 + 4),(LPPOINT)&DAT_10025c88);
    ClientToScreen(*(HWND *)(DAT_100de130 + 4),(LPPOINT)&DAT_10025c90);
    iVar1 = GetSystemMetrics(0x20);
    iVar1 = DAT_10025cc0 + iVar1 * 2;
    iVar2 = GetSystemMetrics(0x21);
    iVar3 = GetSystemMetrics(4);
    iVar2 = DAT_10025cc8 + iVar3 + iVar2 * 2;
    iVar3 = DAT_10022cb4;
    iVar4 = DAT_10022cb0;
    if (param_1 != 0) {
      iVar4 = GetSystemMetrics(0);
      iVar3 = GetSystemMetrics(1);
      iVar3 = (iVar3 - iVar2) / 2;
      iVar4 = (iVar4 - iVar1) / 2;
    }
    SetWindowPos(*(HWND *)(DAT_100de130 + 4),(HWND)0xfffffffe,iVar4,iVar3,iVar1,iVar2,0x40);
  }
  return;
}

