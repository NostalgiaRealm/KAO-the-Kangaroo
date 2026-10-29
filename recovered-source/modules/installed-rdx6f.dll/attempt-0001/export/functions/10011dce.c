/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10011dce FUN_10011dce
 * Signature and identifiers may be inferred. Body: 10011dce-10011e50
 * Decompiler message: 
 */

undefined4 __cdecl FUN_10011dce(uint param_1)

{
  int iVar1;
  int iVar2;
  HANDLE hObject;
  BOOL BVar3;
  DWORD DVar4;
  undefined4 uVar5;
  
  iVar1 = FUN_1000eb68(param_1);
  if (iVar1 != -1) {
    if ((param_1 == 1) || (param_1 == 2)) {
      iVar1 = FUN_1000eb68(2);
      iVar2 = FUN_1000eb68(1);
      if (iVar2 == iVar1) goto LAB_10011e1c;
    }
    hObject = (HANDLE)FUN_1000eb68(param_1);
    BVar3 = CloseHandle(hObject);
    if (BVar3 == 0) {
      DVar4 = GetLastError();
      goto LAB_10011e1e;
    }
  }
LAB_10011e1c:
  DVar4 = 0;
LAB_10011e1e:
  FUN_1000eae9(param_1);
  *(undefined1 *)((&DAT_100e0500)[(int)param_1 >> 5] + 4 + (param_1 & 0x1f) * 0x24) = 0;
  if (DVar4 == 0) {
    uVar5 = 0;
  }
  else {
    FUN_1000e8c5(DVar4);
    uVar5 = 0xffffffff;
  }
  return uVar5;
}

