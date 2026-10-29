// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004012a8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 thunk_FUN_00444650(float *param_1)

{
  ushort uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  uint *puVar8;
  int *piVar9;
  uint uVar10;
  uint uStack_28;
  undefined4 uStack_1c;
  int aiStack_18 [6];
  
  uStack_1c = 0;
  piVar9 = aiStack_18;
  for (iVar7 = 6; iVar7 != 0; iVar7 = iVar7 + -1) {
    *piVar9 = 0;
    piVar9 = piVar9 + 1;
  }
  DAT_0054dd70 = &uStack_1c;
  DAT_0054dd64 = param_1[1];
  DAT_0054dd6c = -999999.0;
  DAT_0054dd60 = 0;
  DAT_0054dd68 = param_1;
  puVar8 = DAT_0063573c;
  for (iVar7 = DAT_00635738; iVar7 != 0; iVar7 = iVar7 + -1) {
    if (((((DAT_0054dd60 & *puVar8) == 0) && ((float)puVar8[1] <= *param_1)) &&
        (*param_1 <= (float)puVar8[4])) &&
       ((((float)puVar8[3] <= param_1[2] && (param_1[2] <= (float)puVar8[6])) &&
        ((float)puVar8[2] <= DAT_0054dd64)))) {
      (*(code *)puVar8[8])(puVar8,1);
      uVar10 = puVar8[0x13];
      if (puVar8[0x6f] == 0) {
        uVar3 = thunk_FUN_004a7c70(*param_1,puVar8[1],puVar8[4]);
        iVar4 = thunk_FUN_004a7a50(DAT_0054dd6c,DAT_0054dd64,puVar8[2],puVar8[5],0x3f800000);
        iVar5 = thunk_FUN_004a7c70(param_1[2],puVar8[3],puVar8[6]);
        uStack_28 = 0;
        if (puVar8[0x16] != 0) {
          do {
            uVar2 = *(uint *)(uVar10 + 0x1c);
            if (((((uVar3 & uVar2) != 0) && ((iVar4 << 0xb & uVar2) != 0)) &&
                ((iVar5 << 0x15 & uVar2) != 0)) &&
               (((float)_DAT_004c7668 < ABS(*(float *)(uVar10 + 4)) &&
                (uVar1 = *(ushort *)(uVar10 + 0x18), (uVar1 & 0x2000) != 0)))) {
              if ((uVar1 & 0x4000) == 0) {
                if ((uVar1 & 0x40) == 0) {
                  iVar6 = FUN_00444990(uVar10,uVar10,puVar8,puVar8[0xe],
                                       *(float *)(uVar10 + 4) < _DAT_004c7084,0);
                }
                else {
                  iVar6 = FUN_00444b50();
                }
                if (iVar6 != 0) goto LAB_004448b8;
              }
            }
            uVar10 = uVar10 + 0x20;
            uStack_28 = uStack_28 + 1;
          } while (uStack_28 < puVar8[0x16]);
        }
      }
      else {
        uVar3 = 0;
        if (puVar8[0x16] != 0) {
          do {
            if (((float)_DAT_004c7668 < ABS(*(float *)(uVar10 + 4))) &&
               (uVar1 = *(ushort *)(uVar10 + 0x18), (uVar1 & 0x2000) != 0)) {
              if ((uVar1 & 0x4000) == 0) {
                if ((uVar1 & 0x40) == 0) {
                  iVar4 = FUN_00444990(uVar10,uVar10,puVar8,puVar8[0xe],
                                       *(float *)(uVar10 + 4) < _DAT_004c7084,0);
                }
                else {
                  iVar4 = FUN_00444b50();
                }
                if (iVar4 != 0) goto LAB_004448b8;
              }
            }
            uVar10 = uVar10 + 0x20;
            uVar3 = uVar3 + 1;
          } while (uVar3 < puVar8[0x16]);
        }
      }
    }
    puVar8 = puVar8 + 0x80;
  }
LAB_004448b8:
  if (aiStack_18[3] == 0) {
    return 0;
  }
  param_1[1] = DAT_0054dd6c;
  return 1;
}


