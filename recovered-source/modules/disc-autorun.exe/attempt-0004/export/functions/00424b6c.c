/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00424b6c reviewed_launcher_00424b6c
 * Signature and identifiers may be inferred. Body: 00424b6c-00424bd9
 * Decompiler message: 
 */

void reviewed_launcher_00424b6c(int param_1,undefined4 *param_2)

{
  int iVar1;
  uint *puVar2;
  uint auStack_98 [35];
  
  if (((PTR_DAT_0047cde8[8] == '\0') || (*(int *)PTR_DAT_0047cde0 == 2)) ||
     ((*(byte *)((int)param_2 + 5) & 8) == 0)) {
    FUN_0042f71c(param_1,param_2);
  }
  else {
    puVar2 = auStack_98;
    for (iVar1 = 0x23; iVar1 != 0; iVar1 = iVar1 + -1) {
      *puVar2 = *param_2;
      param_2 = param_2 + 1;
      puVar2 = puVar2 + 1;
    }
    auStack_98[1] = auStack_98[1] & 0xfffff7ff;
    FUN_0042f71c(param_1,auStack_98);
    if (*(HWND *)(param_1 + 0x14c) != (HWND)0x0) {
      SendMessageA(*(HWND *)(param_1 + 0x14c),0xcf,1,0);
    }
  }
  return;
}

