/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004030f3 reviewed_ilt_target_00445ee0
 * Signature and identifiers may be inferred. Body: 004030f3-004030f7
 * Decompiler message: 
 */

void reviewed_ilt_target_00445ee0
               (byte *param_1,int param_2,int param_3,int param_4,int param_5,int param_6)

{
  byte bVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  byte *pbVar5;
  uint unaff_EBX;
  uint uVar6;
  uint unaff_EBP;
  uint *puVar7;
  uint *puVar8;
  int iStack_428;
  byte abStack_420 [4];
  byte abStack_41c [4];
  uint *puStack_418;
  byte abStack_414 [4];
  int iStack_410;
  char acStack_40c [4];
  char acStack_408 [4];
  char acStack_404 [4];
  uint auStack_400 [256];
  
  iVar3 = (*DAT_005ccd48)();
  if (iVar3 == 0) {
    thunk_FUN_0042ec60(s_DrawBitmap8B__unable_to_lock_fra_004d2b60);
  }
  iVar4 = (*DAT_005ccd60)();
  iStack_410 = iVar4;
  (*DAT_005ccd6c)(acStack_404,abStack_420,acStack_408,abStack_41c,acStack_40c,abStack_414);
  puStack_418 = (uint *)(iVar4 * param_6 + iVar3 + (DAT_00632c98 >> 3) * param_5);
  if (DAT_00632c98 == 0x20) {
    iStack_428 = 0x100;
    pbVar5 = (byte *)(param_2 + 1);
    puVar7 = auStack_400;
    do {
      iStack_428 = iStack_428 + -1;
      *puVar7 = (uint)(pbVar5[-1] >> (8U - acStack_40c[0] & 0x1f)) << (abStack_414[0] & 0x1f) |
                (uint)(pbVar5[1] >> (8U - acStack_404[0] & 0x1f)) << (abStack_420[0] & 0x1f) |
                (uint)(*pbVar5 >> (8U - acStack_408[0] & 0x1f)) << (abStack_41c[0] & 0x1f);
      pbVar5 = pbVar5 + 4;
      puVar7 = puVar7 + 1;
    } while (iStack_428 != 0);
    puVar7 = puStack_418;
    uVar2 = 0x20;
    iVar3 = param_3;
    puVar8 = puStack_418;
    if (param_4 != 0) {
      do {
        for (; DAT_00632c98 = uVar2, iVar3 != 0; iVar3 = iVar3 + -1) {
          bVar1 = *param_1;
          param_1 = param_1 + 1;
          *puVar7 = auStack_400[bVar1];
          puVar7 = puVar7 + 1;
          uVar2 = DAT_00632c98;
        }
        param_4 = param_4 + -1;
        puVar7 = (uint *)((int)puVar8 + iStack_410);
        uVar2 = DAT_00632c98;
        iVar3 = param_3;
        puVar8 = (uint *)((int)puVar8 + iStack_410);
      } while (param_4 != 0);
      (*DAT_005ccd4c)();
      return;
    }
  }
  else {
    iStack_428._0_1_ = 8 - acStack_408[0];
    iVar3 = 0x100;
    pbVar5 = (byte *)(param_2 + 1);
    puVar7 = auStack_400;
    do {
      uVar6 = CONCAT22((short)(unaff_EBX >> 0x10),
                       (ushort)(pbVar5[1] >> (8U - acStack_404[0] & 0x1f))) <<
              (abStack_420[0] & 0x1f);
      unaff_EBX = CONCAT22((short)(uVar6 >> 0x10),(ushort)(*pbVar5 >> ((byte)iStack_428 & 0x1f))) <<
                  (abStack_41c[0] & 0x1f);
      unaff_EBP = CONCAT22((short)(unaff_EBP >> 0x10),
                           (ushort)(pbVar5[-1] >> (8U - acStack_40c[0] & 0x1f))) <<
                  (abStack_414[0] & 0x1f) | uVar6 | unaff_EBX;
      iVar3 = iVar3 + -1;
      *(short *)puVar7 = (short)unaff_EBP;
      pbVar5 = pbVar5 + 4;
      puVar7 = (uint *)((int)puVar7 + 2);
      puVar8 = puStack_418;
    } while (iVar3 != 0);
    for (; puVar7 = puVar8, iVar3 = param_3, param_4 != 0; param_4 = param_4 + -1) {
      for (; iVar3 != 0; iVar3 = iVar3 + -1) {
        bVar1 = *param_1;
        param_1 = param_1 + 1;
        *(undefined2 *)puVar7 = *(undefined2 *)((int)auStack_400 + (uint)bVar1 * 2);
        puVar7 = (uint *)((int)puVar7 + 2);
      }
      puVar8 = (uint *)((int)puVar8 + iStack_410);
    }
  }
  (*DAT_005ccd4c)();
  return;
}

