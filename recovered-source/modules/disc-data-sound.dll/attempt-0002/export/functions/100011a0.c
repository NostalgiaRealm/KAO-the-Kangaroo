/* Module: disc-data-sound.dll; SHA256: b22b824af6d2f91898700721c20215380f233e795596535b01f4299832b74f5b
 * Function: 100011a0 FUN_100011a0
 * Signature and identifiers may be inferred. Body: 100011a0-10001394
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_100011a0(void)

{
  bool bVar1;
  int iVar2;
  undefined3 extraout_var;
  uint uVar3;
  undefined4 extraout_ECX;
  undefined4 uVar4;
  undefined4 extraout_ECX_00;
  uint *puVar5;
  uint uVar6;
  int *piVar7;
  int iVar8;
  uint uVar9;
  int local_98 [6];
  int aiStack_80 [32];
  
  aiStack_80[4] = 0xac44;
  aiStack_80[7] = 0xac44;
  aiStack_80[2] = 0x2b11;
  aiStack_80[3] = 0x5622;
  aiStack_80[5] = 0x2b11;
  aiStack_80[6] = 0x5622;
  local_98[0] = 0x10;
  local_98[1] = 0x10;
  DAT_10007e6c = 1;
  _DAT_10007d30 = 0;
  _DAT_10007d28 = _malloc(10);
  _DAT_10007d38 = 1;
  FUN_1000141c(_DAT_10007d28,(byte *)s_No_sound_10007078);
  Ordinal_2(FUN_100010b0,&DAT_10007d28);
  uVar9 = 1;
  if (1 < DAT_10007e6c) {
    puVar5 = (uint *)&DAT_10007d48;
    do {
      uVar6 = 0;
      puVar5[1] = 0;
      iVar2 = Ordinal_1(puVar5[-1],&DAT_10007e70,0);
      if ((iVar2 == 0) &&
         (iVar2 = (**(code **)(*DAT_10007e70 + 0x18))(DAT_10007e70,DAT_10007d24,2), iVar2 == 0)) {
        piVar7 = aiStack_80 + 6;
        for (iVar2 = 0x18; iVar2 != 0; iVar2 = iVar2 + -1) {
          *piVar7 = 0;
          piVar7 = piVar7 + 1;
        }
        aiStack_80[6] = 0x60;
        iVar2 = (**(code **)(*DAT_10007e70 + 0x10))(DAT_10007e70,aiStack_80 + 6);
        if (iVar2 == 0) {
          uVar3 = 0;
          *puVar5 = 0;
          if ((aiStack_80[7] & 1U) != 0) {
            *puVar5 = 1;
          }
          if ((aiStack_80[7] & 2U) != 0) {
            *puVar5 = *puVar5 | 3;
          }
          if ((aiStack_80[7] & 4U) != 0) {
            *puVar5 = *puVar5 | 4;
          }
          uVar4 = extraout_ECX;
          if ((aiStack_80[7] & 8U) != 0) {
            uVar3 = *puVar5 | 0xc;
            *puVar5 = uVar3;
          }
          do {
            if ((*puVar5 & 2) == 0) {
              iVar2 = *(int *)((int)aiStack_80 + uVar6);
              uVar3 = CONCAT22((short)(uVar3 >> 0x10),
                               *(undefined2 *)((int)local_98 + (uVar6 - 0x18)));
              iVar8 = 1;
            }
            else {
              iVar2 = *(int *)((int)aiStack_80 + uVar6);
              uVar3 = CONCAT22((short)((uint)uVar4 >> 0x10),
                               *(undefined2 *)((int)local_98 + (uVar6 - 0x18)));
              iVar8 = 2;
            }
            bVar1 = FUN_10001000(iVar8,uVar3,iVar2);
            *(uint *)((int)local_98 + uVar6) = CONCAT31(extraout_var,bVar1);
            uVar3 = (**(code **)(*DAT_10007d20 + 8))(DAT_10007d20);
            uVar6 = uVar6 + 4;
            uVar4 = extraout_ECX_00;
          } while (uVar6 < 0x18);
          if ((local_98[0] != 0) && (local_98[3] != 0)) {
            *puVar5 = *puVar5 | 0x10;
          }
          if ((local_98[1] != 0) && (local_98[4] != 0)) {
            *puVar5 = *puVar5 | 0x20;
          }
          if ((local_98[2] != 0) && (local_98[5] != 0)) {
            *puVar5 = *puVar5 | 0x40;
          }
          (**(code **)(*DAT_10007e70 + 8))(DAT_10007e70);
          puVar5[1] = 1;
        }
      }
      uVar9 = uVar9 + 1;
      puVar5 = puVar5 + 5;
    } while (uVar9 < DAT_10007e6c);
  }
  return;
}

