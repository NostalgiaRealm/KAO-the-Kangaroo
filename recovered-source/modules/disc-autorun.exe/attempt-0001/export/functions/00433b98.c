/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00433b98 FUN_00433b98
 * Signature and identifiers may be inferred. Body: 00433b98-00433bf7
 * Decompiler message: 
 */

bool FUN_00433b98(int *param_1,HWND param_2,int param_3,int param_4)

{
  bool bVar1;
  bool bVar2;
  
  bVar2 = false;
  bVar1 = FUN_00437d5c((int)param_1);
  if (bVar1) {
    if (*(char *)((int)param_1 + 0x62) == '\0') {
      FUN_00433b0c(param_1,param_1[0x1c],param_1[0x1a],param_1[0x1b]);
    }
    FUN_00433a40((int)param_1);
    bVar2 = FUN_00433bf8((int)param_1,param_2,param_3,param_4);
    if (bVar2) {
      ShowCursor(0);
    }
  }
  return bVar2;
}

