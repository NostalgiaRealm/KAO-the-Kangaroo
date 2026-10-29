/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045744c FUN_0045744c
 * Signature and identifiers may be inferred. Body: 0045744c-004574ae
 * Decompiler message: 
 */

void FUN_0045744c(int param_1,byte param_2)

{
  int iVar1;
  undefined4 uStack_a4;
  undefined4 local_a0;
  ushort local_9c;
  
  if (param_2 == 0) {
    FUN_0045752c(param_1,0);
  }
  else if (param_2 == 1) {
    iVar1 = FUN_0045750c(param_1);
    if (iVar1 < 10) {
      FUN_0045752c(param_1,10);
    }
  }
  FUN_00457328(param_1,&uStack_a4);
  local_a0 = 0x20;
  local_9c = (ushort)param_2;
  FUN_00457378(param_1,(int)&uStack_a4);
  return;
}

