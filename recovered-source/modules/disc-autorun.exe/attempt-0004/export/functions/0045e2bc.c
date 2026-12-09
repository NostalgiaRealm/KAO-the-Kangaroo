/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045e2bc FUN_0045e2bc
 * Signature and identifiers may be inferred. Body: 0045e2bc-0045e2fb
 * Decompiler message: 
 */

void FUN_0045e2bc(int param_1)

{
  undefined4 *puVar1;
  int iVar2;
  
  puVar1 = (undefined4 *)(*(code *)**(undefined4 **)(param_1 + 4))(param_1,1,0x48);
  *(undefined4 **)(param_1 + 0x1ae) = puVar1;
  *puVar1 = FUN_0045d86c;
  puVar1[1] = FUN_0045de20;
  iVar2 = 0;
  puVar1 = puVar1 + 0xe;
  do {
    *puVar1 = 0;
    puVar1[-4] = 0;
    iVar2 = iVar2 + 1;
    puVar1 = puVar1 + 1;
  } while (iVar2 < 4);
  return;
}

