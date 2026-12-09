/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00469740 FUN_00469740
 * Signature and identifiers may be inferred. Body: 00469740-00469789
 * Decompiler message: 
 */

void FUN_00469740(int param_1,undefined4 *param_2,int *param_3,int param_4,int param_5)

{
  uint uVar1;
  int iVar2;
  undefined1 *puVar3;
  undefined1 *puVar4;
  uint uVar5;
  
  uVar1 = *(uint *)(param_1 + 0x18);
  iVar2 = *(int *)(param_1 + 0x20);
  while( true ) {
    param_4 = param_4 + -1;
    if (param_4 < 0) break;
    puVar4 = (undefined1 *)*param_2;
    param_2 = param_2 + 1;
    puVar3 = *(undefined1 **)(*param_3 + param_5 * 4);
    uVar5 = 0;
    param_5 = param_5 + 1;
    if (uVar1 != 0) {
      do {
        uVar5 = uVar5 + 1;
        *puVar3 = *puVar4;
        puVar3 = puVar3 + 1;
        puVar4 = puVar4 + iVar2;
      } while (uVar5 < uVar1);
    }
  }
  return;
}

