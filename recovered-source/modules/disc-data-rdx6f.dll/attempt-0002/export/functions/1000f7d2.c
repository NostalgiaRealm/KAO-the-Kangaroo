/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000f7d2 FUN_1000f7d2
 * Signature and identifiers may be inferred. Body: 1000f7d2-1000f8f3
 * Decompiler message: 
 */

uint __cdecl FUN_1000f7d2(int param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  uint uVar14;
  uint uVar15;
  
  uVar15 = (uint)DAT_100dedb4;
  if (param_1 == 0) {
    uVar15 = 0xffffffff;
  }
  else {
    uVar1 = FUN_10011535(1,uVar15,0x15,(char *)(param_1 + 0xc));
    uVar2 = FUN_10011535(1,uVar15,0x14,(char *)(param_1 + 0x10));
    uVar3 = FUN_10011535(1,uVar15,0x16,(char *)(param_1 + 0x14));
    uVar4 = FUN_10011535(1,uVar15,0x17,(char *)(param_1 + 0x18));
    uVar5 = FUN_10011535(1,uVar15,0x18,(char *)(param_1 + 0x1c));
    FUN_1000f8f4(*(char **)(param_1 + 0x1c));
    uVar6 = FUN_10011535(1,uVar15,0x50,(char *)(param_1 + 0x20));
    uVar7 = FUN_10011535(1,uVar15,0x51,(char *)(param_1 + 0x24));
    uVar8 = FUN_10011535(0,uVar15,0x1a,(char *)(param_1 + 0x28));
    uVar9 = FUN_10011535(0,uVar15,0x19,(char *)(param_1 + 0x29));
    uVar10 = FUN_10011535(0,uVar15,0x54,(char *)(param_1 + 0x2a));
    uVar11 = FUN_10011535(0,uVar15,0x55,(char *)(param_1 + 0x2b));
    uVar12 = FUN_10011535(0,uVar15,0x56,(char *)(param_1 + 0x2c));
    uVar13 = FUN_10011535(0,uVar15,0x57,(char *)(param_1 + 0x2d));
    uVar14 = FUN_10011535(0,uVar15,0x52,(char *)(param_1 + 0x2e));
    uVar15 = FUN_10011535(0,uVar15,0x53,(char *)(param_1 + 0x2f));
    uVar15 = uVar15 | uVar1 | uVar2 | uVar3 | uVar4 | uVar5 | uVar6 | uVar7 | uVar8 | uVar9 | uVar10
                      | uVar11 | uVar12 | uVar13 | uVar14;
  }
  return uVar15;
}

