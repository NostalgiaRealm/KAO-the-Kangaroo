/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043b29c reviewed_launcher_0043b29c
 * Signature and identifiers may be inferred. Body: 0043b29c-0043b2dd
 * Decompiler message: 
 */

void reviewed_launcher_0043b29c
               (int param_1,undefined4 param_2,undefined4 *param_3,undefined1 param_4)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 auStack_14 [4];
  
  puVar2 = auStack_14;
  for (iVar1 = 4; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = *param_3;
    param_3 = param_3 + 1;
    puVar2 = puVar2 + 1;
  }
  if (*(short *)(param_1 + 0x8a) != 0) {
    (**(code **)(param_1 + 0x88))
              (*(undefined4 *)(param_1 + 0x8c),param_1,param_2,
               CONCAT31((int3)((uint)auStack_14 >> 8),param_4),auStack_14);
  }
  return;
}

