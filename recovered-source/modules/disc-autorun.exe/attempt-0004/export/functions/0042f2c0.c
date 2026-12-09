/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042f2c0 FUN_0042f2c0
 * Signature and identifiers may be inferred. Body: 0042f2c0-0042f2fb
 * Decompiler message: 
 */

void FUN_0042f2c0(int param_1,int param_2)

{
  undefined4 *puVar1;
  int iVar2;
  
  puVar1 = *(undefined4 **)(param_1 + 0x134);
  if (puVar1 == (undefined4 *)0x0) {
    iVar2 = 0;
  }
  else {
    iVar2 = puVar1[2];
  }
  if (param_2 < iVar2) {
    FUN_0040f860(puVar1,param_2);
  }
  else {
    FUN_0040f860(*(undefined4 **)(param_1 + 0x180),param_2 - iVar2);
  }
  return;
}

