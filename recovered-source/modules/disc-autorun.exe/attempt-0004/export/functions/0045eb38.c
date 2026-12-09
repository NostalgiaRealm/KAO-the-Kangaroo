/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045eb38 FUN_0045eb38
 * Signature and identifiers may be inferred. Body: 0045eb38-0045eb81
 * Decompiler message: 
 */

void FUN_0045eb38(int param_1,int *param_2,int param_3,int param_4,undefined4 *param_5)

{
  undefined1 uVar1;
  uint uVar2;
  undefined1 *puVar3;
  undefined1 *puVar4;
  uint uVar5;
  
  uVar2 = *(uint *)(param_1 + 0x6c);
  while( true ) {
    param_4 = param_4 + -1;
    if (param_4 < 0) break;
    uVar5 = 0;
    puVar3 = *(undefined1 **)(*param_2 + param_3 * 4);
    puVar4 = (undefined1 *)*param_5;
    param_3 = param_3 + 1;
    param_5 = param_5 + 1;
    if (uVar2 != 0) {
      do {
        uVar5 = uVar5 + 1;
        puVar4[2] = *puVar3;
        puVar4[1] = *puVar3;
        uVar1 = *puVar3;
        puVar3 = puVar3 + 1;
        *puVar4 = uVar1;
        puVar4 = puVar4 + 3;
      } while (uVar5 < uVar2);
    }
  }
  return;
}

