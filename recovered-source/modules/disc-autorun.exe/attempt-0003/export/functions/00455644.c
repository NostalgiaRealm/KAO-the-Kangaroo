/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00455644 reviewed_launcher_00455644
 * Signature and identifiers may be inferred. Body: 00455644-00455675
 * Decompiler message: 
 */

void reviewed_launcher_00455644(int *param_1,undefined4 *param_2)

{
  int iVar1;
  undefined4 *puVar2;
  byte bVar3;
  undefined4 auStack_1c [4];
  
  bVar3 = 0;
  FUN_00454ca0(param_1,(int)auStack_1c);
  puVar2 = auStack_1c;
  for (iVar1 = 4; iVar1 != 0; iVar1 = iVar1 + -1) {
    *param_2 = *puVar2;
    puVar2 = puVar2 + (uint)bVar3 * -2 + 1;
    param_2 = param_2 + (uint)bVar3 * -2 + 1;
  }
  FUN_0042e73c();
  return;
}

