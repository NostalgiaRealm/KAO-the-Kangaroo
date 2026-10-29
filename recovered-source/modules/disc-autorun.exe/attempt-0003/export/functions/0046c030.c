/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0046c030 FUN_0046c030
 * Signature and identifiers may be inferred. Body: 0046c030-0046c057
 * Decompiler message: 
 */

undefined4 FUN_0046c030(undefined4 *param_1)

{
  undefined4 *puVar1;
  int iVar2;
  
  puVar1 = *(undefined4 **)(param_1[8] + 0x14);
  iVar2 = (*(code *)puVar1[3])();
  if (iVar2 == 0) {
    return 0;
  }
  *param_1 = *puVar1;
  param_1[1] = puVar1[1];
  return 1;
}

