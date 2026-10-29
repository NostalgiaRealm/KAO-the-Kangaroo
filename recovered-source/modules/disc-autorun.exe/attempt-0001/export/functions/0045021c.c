/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045021c FUN_0045021c
 * Signature and identifiers may be inferred. Body: 0045021c-0045025a
 * Decompiler message: 
 */

uint FUN_0045021c(int *param_1)

{
  uint uVar1;
  
  uVar1 = FUN_0040fdcc(param_1[0x1e]);
  if (*(int *)(param_1[0x1e] + 4) <= (int)uVar1) {
    uVar1 = FUN_00438064(param_1,(int *)0x0,(int *)0x0);
    FUN_0040fce4(param_1[0x1e],uVar1 + 1);
  }
  FUN_0040fd88(param_1[0x1e],uVar1,'\x01');
  return uVar1;
}

