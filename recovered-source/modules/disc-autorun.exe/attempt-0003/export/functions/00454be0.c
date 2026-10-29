/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00454be0 reviewed_launcher_00454be0
 * Signature and identifiers may be inferred. Body: 00454be0-00454c63
 * Decompiler message: 
 */

void reviewed_launcher_00454be0(int *param_1)

{
  bool bVar1;
  int iVar2;
  
  FUN_0042f584(param_1);
  if (param_1[0x7f] != 0) {
    bVar1 = FUN_00437d5c(param_1[0x7f]);
    if (bVar1) {
      iVar2 = FUN_00437f30((int *)param_1[0x7f]);
      FUN_0042d260((int)param_1,0x1303,0,iVar2);
    }
  }
  if (param_1[0x85] != 0) {
    FUN_004551dc(param_1);
  }
  if (param_1[0x82] != 0) {
    (**(code **)(*(int *)param_1[0x84] + 8))((int *)param_1[0x84],param_1[0x82]);
    FUN_00455020(param_1,param_1[0x81]);
    FUN_00402e44((int *)param_1[0x82]);
    param_1[0x82] = 0;
  }
  return;
}

