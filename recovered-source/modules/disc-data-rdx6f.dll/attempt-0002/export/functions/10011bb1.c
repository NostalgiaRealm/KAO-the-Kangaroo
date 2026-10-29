/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 10011bb1 FUN_10011bb1
 * Signature and identifiers may be inferred. Body: 10011bb1-10011c3b
 * Decompiler message: 
 */

int __thiscall FUN_10011bb1(void *this,byte *param_1)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  byte *pbVar5;
  undefined1 *puVar6;
  
  while( true ) {
    if (DAT_10020a98 < 2) {
      uVar1 = (byte)PTR_DAT_10020aa4[(uint)*param_1 * 2] & 8;
      this = PTR_DAT_10020aa4;
    }
    else {
      puVar6 = &DAT_00000008;
      uVar1 = FUN_1000aeaa(this,(uint)*param_1,8);
      this = puVar6;
    }
    if (uVar1 == 0) break;
    param_1 = param_1 + 1;
  }
  uVar1 = (uint)*param_1;
  pbVar5 = param_1 + 1;
  if ((uVar1 == 0x2d) || (uVar4 = uVar1, uVar1 == 0x2b)) {
    uVar4 = (uint)*pbVar5;
    pbVar5 = param_1 + 2;
  }
  iVar3 = 0;
  while( true ) {
    if (DAT_10020a98 < 2) {
      uVar2 = (byte)PTR_DAT_10020aa4[uVar4 * 2] & 4;
    }
    else {
      puVar6 = (undefined1 *)0x4;
      uVar2 = FUN_1000aeaa(this,uVar4,4);
      this = puVar6;
    }
    if (uVar2 == 0) break;
    iVar3 = (uVar4 - 0x30) + iVar3 * 10;
    uVar4 = (uint)*pbVar5;
    pbVar5 = pbVar5 + 1;
  }
  if (uVar1 == 0x2d) {
    iVar3 = -iVar3;
  }
  return iVar3;
}

