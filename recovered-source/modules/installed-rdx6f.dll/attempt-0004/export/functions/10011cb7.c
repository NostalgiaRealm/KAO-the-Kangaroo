/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10011cb7 gap_routine_10011cb7
 * Signature and identifiers may be inferred. Body: 10011cb7-10011d70
 * Decompiler message: 
 */

undefined8 __thiscall gap_routine_10011cb7(undefined1 *param_1,byte *param_2)

{
  ulonglong uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  byte *pbVar7;
  bool bVar8;
  longlong lVar9;
  undefined1 *puVar10;
  
  while( true ) {
    if (DAT_10020a98 < 2) {
      uVar2 = (byte)PTR_DAT_10020aa4[(uint)*param_2 * 2] & 8;
      param_1 = PTR_DAT_10020aa4;
    }
    else {
      puVar10 = &DAT_00000008;
      uVar2 = FUN_1000af1a(param_1,(uint)*param_2,8);
      param_1 = puVar10;
    }
    if (uVar2 == 0) break;
    param_2 = param_2 + 1;
  }
  uVar2 = (uint)*param_2;
  pbVar7 = param_2 + 1;
  if ((uVar2 == 0x2d) || (uVar6 = uVar2, uVar2 == 0x2b)) {
    uVar6 = (uint)*pbVar7;
    pbVar7 = param_2 + 2;
  }
  iVar5 = 0;
  uVar1 = ZEXT48(param_1);
  while( true ) {
    iVar4 = (int)(uVar1 >> 0x20);
    if (DAT_10020a98 < 2) {
      uVar3 = (byte)PTR_DAT_10020aa4[uVar6 * 2] & 4;
    }
    else {
      uVar3 = FUN_1000af1a((void *)uVar1,uVar6,4);
    }
    if (uVar3 == 0) break;
    lVar9 = gap_routine_10012690(iVar5,iVar4,10,0);
    uVar1 = lVar9 + (int)(uVar6 - 0x30);
    iVar5 = (int)uVar1;
    uVar6 = (uint)*pbVar7;
    pbVar7 = pbVar7 + 1;
  }
  if (uVar2 == 0x2d) {
    bVar8 = iVar5 != 0;
    iVar5 = -iVar5;
    iVar4 = -(iVar4 + (uint)bVar8);
  }
  return CONCAT44(iVar4,iVar5);
}

