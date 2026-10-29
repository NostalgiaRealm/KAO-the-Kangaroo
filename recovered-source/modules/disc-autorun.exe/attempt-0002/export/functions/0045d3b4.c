/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045d3b4 FUN_0045d3b4
 * Signature and identifiers may be inferred. Body: 0045d3b4-0045d7f6
 * Decompiler message: 
 */

undefined4 FUN_0045d3b4(int *param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 *puVar4;
  uint uVar5;
  int iVar6;
  undefined4 uVar7;
  uint uVar8;
  int iVar9;
  short *psVar10;
  int iVar11;
  int *piVar12;
  byte bVar13;
  uint uVar14;
  int iVar15;
  uint uVar16;
  short local_154;
  short local_150;
  int local_14c;
  int local_148;
  int local_138;
  int *local_134;
  int *local_130;
  undefined4 local_12c;
  undefined4 local_128;
  undefined4 local_124;
  uint local_120;
  int local_11c;
  int *local_118;
  int local_114;
  int aiStack_110 [64];
  
  iVar1 = *(int *)((int)param_1 + 0x1ae);
  iVar2 = *(int *)((int)param_1 + 0x186);
  bVar13 = (byte)*(undefined4 *)((int)param_1 + 0x18e);
  uVar14 = 1 << (bVar13 & 0x1f);
  uVar5 = -1 << (bVar13 & 0x1f);
  if (((param_1[0x44] == 0) || (*(int *)(iVar1 + 0x28) != 0)) ||
     (iVar6 = FUN_0045cd44((int)param_1), iVar6 != 0)) {
    local_12c = *(undefined4 *)param_1[5];
    local_128 = ((undefined4 *)param_1[5])[1];
    local_124 = *(undefined4 *)((int)param_1 + 0x192);
    iVar6 = *(int *)(iVar1 + 0xc);
    uVar16 = *(uint *)(iVar1 + 8);
    local_114 = iVar1 + 0x10;
    local_148 = *(int *)(iVar1 + 0x14);
    iVar3 = *param_2;
    iVar11 = *(int *)(iVar1 + 0x3c);
    local_138 = 0;
    local_14c = *(int *)((int)param_1 + 0x182);
    local_154 = (short)uVar14;
    local_150 = (short)uVar5;
    local_118 = param_1;
    if (local_148 == 0) {
      local_130 = aiStack_110;
      local_134 = &DAT_0047bf98 + local_14c;
      for (; local_14c <= iVar2; local_14c = local_14c + 1) {
        if (iVar6 < 8) {
          iVar6 = FUN_0045dba4(&local_12c,uVar16,iVar6,0);
          if (iVar6 == 0) goto LAB_0045d7c1;
          iVar6 = local_11c;
          uVar16 = local_120;
          if (7 < local_11c) goto LAB_0045d4fa;
          iVar15 = 1;
LAB_0045d52a:
          uVar8 = FUN_0045dcb4(&local_12c,uVar16,iVar6,iVar15,iVar11);
          iVar6 = local_11c;
          uVar16 = local_120;
          if ((int)uVar8 < 0) goto LAB_0045d7c1;
        }
        else {
LAB_0045d4fa:
          uVar8 = (int)uVar16 >> ((char)iVar6 - 8U & 0x1f) & 0xff;
          iVar15 = *(int *)(iVar11 + 0xd4 + uVar8 * 4);
          if (iVar15 == 0) {
            iVar15 = 9;
            goto LAB_0045d52a;
          }
          uVar8 = (uint)*(byte *)(iVar11 + 0x4d4 + uVar8);
          iVar6 = iVar6 - iVar15;
        }
        iVar15 = (int)uVar8 >> 4;
        if ((uVar8 & 0xf) == 0) {
          uVar8 = 0;
          if (iVar15 != 0xf) {
            local_148 = 1 << ((byte)iVar15 & 0x1f);
            if (iVar15 != 0) {
              if ((iVar6 < iVar15) &&
                 (iVar11 = FUN_0045dba4(&local_12c,uVar16,iVar6,iVar15), iVar6 = local_11c,
                 uVar16 = local_120, iVar11 == 0)) goto LAB_0045d7c1;
              iVar6 = iVar6 - iVar15;
              local_148 = local_148 + ((int)uVar16 >> ((byte)iVar6 & 0x1f) & local_148 - 1U);
            }
            break;
          }
        }
        else {
          if ((uVar8 & 0xf) != 1) {
            *(undefined4 *)(*param_1 + 0x14) = 0x72;
            (**(code **)(*param_1 + 4))(param_1,0xffffffff);
          }
          if ((iVar6 < 1) &&
             (iVar9 = FUN_0045dba4(&local_12c,uVar16,iVar6,1), iVar6 = local_11c, uVar16 = local_120
             , iVar9 == 0)) goto LAB_0045d7c1;
          iVar6 = iVar6 + -1;
          uVar8 = uVar5;
          if (((int)uVar16 >> ((byte)iVar6 & 0x1f) & 1U) != 0) {
            uVar8 = uVar14;
          }
        }
        do {
          psVar10 = (short *)(*local_134 * 2 + iVar3);
          if (*psVar10 == 0) {
            iVar15 = iVar15 + -1;
            if (iVar15 < 0) break;
          }
          else {
            if ((iVar6 < 1) &&
               (iVar9 = FUN_0045dba4(&local_12c,uVar16,iVar6,1), iVar6 = local_11c,
               uVar16 = local_120, iVar9 == 0)) goto LAB_0045d7c1;
            iVar6 = iVar6 + -1;
            if ((((int)uVar16 >> ((byte)iVar6 & 0x1f) & 1U) != 0) && (((int)*psVar10 & uVar14) == 0)
               ) {
              if (*psVar10 < 0) {
                *psVar10 = *psVar10 + local_150;
              }
              else {
                *psVar10 = *psVar10 + local_154;
              }
            }
          }
          local_14c = local_14c + 1;
          local_134 = local_134 + 1;
        } while (local_14c <= iVar2);
        if (uVar8 != 0) {
          iVar15 = *local_134;
          *(short *)(iVar3 + iVar15 * 2) = (short)uVar8;
          *local_130 = iVar15;
          local_138 = local_138 + 1;
          local_130 = local_130 + 1;
        }
        local_134 = local_134 + 1;
      }
    }
    if (local_148 != 0) {
      for (; local_14c <= iVar2; local_14c = local_14c + 1) {
        psVar10 = (short *)((&DAT_0047bf98)[local_14c] * 2 + iVar3);
        if (*psVar10 != 0) {
          if ((iVar6 < 1) &&
             (iVar11 = FUN_0045dba4(&local_12c,uVar16,iVar6,1), iVar6 = local_11c,
             uVar16 = local_120, iVar11 == 0)) {
LAB_0045d7c1:
            piVar12 = aiStack_110 + local_138;
            for (; 0 < local_138; local_138 = local_138 + -1) {
              piVar12 = piVar12 + -1;
              *(undefined2 *)(iVar3 + *piVar12 * 2) = 0;
            }
            return 0;
          }
          iVar6 = iVar6 + -1;
          if ((((int)uVar16 >> ((byte)iVar6 & 0x1f) & 1U) != 0) && (((int)*psVar10 & uVar14) == 0))
          {
            if (*psVar10 < 0) {
              *psVar10 = *psVar10 + local_150;
            }
            else {
              *psVar10 = *psVar10 + local_154;
            }
          }
        }
      }
      local_148 = local_148 + -1;
    }
    puVar4 = (undefined4 *)param_1[5];
    *puVar4 = local_12c;
    puVar4[1] = local_128;
    *(undefined4 *)((int)param_1 + 0x192) = local_124;
    *(uint *)(iVar1 + 8) = uVar16;
    *(int *)(iVar1 + 0xc) = iVar6;
    *(int *)(iVar1 + 0x14) = local_148;
    *(int *)(iVar1 + 0x28) = *(int *)(iVar1 + 0x28) + -1;
    uVar7 = 1;
  }
  else {
    uVar7 = 0;
  }
  return uVar7;
}

