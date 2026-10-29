/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043aff8 FUN_0043aff8
 * Signature and identifiers may be inferred. Body: 0043aff8-0043b040
 * Decompiler message: 
 */

undefined4 FUN_0043aff8(int param_1)

{
  undefined4 uVar1;
  HMENU pHVar2;
  
  if (*(int *)(param_1 + 0x28) == 0) {
    uVar1 = FUN_00402fbc(*(int **)(param_1 + 4),(int)&PTR_FUN_00439e00);
    if ((char)uVar1 == '\0') {
      pHVar2 = CreateMenu();
      *(HMENU *)(param_1 + 0x28) = pHVar2;
    }
    else {
      pHVar2 = CreatePopupMenu();
      *(HMENU *)(param_1 + 0x28) = pHVar2;
    }
    if (*(int *)(param_1 + 0x28) == 0) {
      FUN_0043a190((undefined4 *)PTR_PTR_0047ca58);
    }
    FUN_0043adec(param_1);
  }
  return *(undefined4 *)(param_1 + 0x28);
}

