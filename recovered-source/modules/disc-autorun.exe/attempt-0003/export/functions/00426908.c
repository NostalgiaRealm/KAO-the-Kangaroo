/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00426908 reviewed_launcher_00426908
 * Signature and identifiers may be inferred. Body: 00426908-00426938
 * Decompiler message: 
 */

undefined4 reviewed_launcher_00426908(int param_1)

{
  bool bVar1;
  HWND pHVar2;
  undefined4 uVar3;
  
  uVar3 = 0;
  bVar1 = FUN_00432690(param_1);
  if (bVar1) {
    pHVar2 = GetFocus();
    if ((pHVar2 == *(HWND *)(param_1 + 0x208)) || (pHVar2 == *(HWND *)(param_1 + 0x20c))) {
      uVar3 = 1;
    }
    else {
      uVar3 = 0;
    }
  }
  return uVar3;
}

