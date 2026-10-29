/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045fbc4 FUN_0045fbc4
 * Signature and identifiers may be inferred. Body: 0045fbc4-0045ff93
 * Decompiler message: 
 */

void FUN_0045fbc4(int param_1,int *param_2)

{
  int *piVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  short *psVar6;
  int iVar7;
  int iVar8;
  int local_4c;
  int local_48;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  
  iVar3 = *(int *)(*(int *)(param_1 + 0x1be) + 0x18);
  local_4c = *param_2;
  local_48 = param_2[1];
  local_44 = param_2[2];
  local_40 = param_2[3];
  local_3c = param_2[4];
  iVar8 = param_2[5];
  if (local_4c < local_48) {
    piVar1 = (int *)(iVar3 + local_4c * 4);
    for (iVar5 = local_4c; iVar7 = local_44, iVar5 <= local_48; iVar5 = iVar5 + 1) {
      for (; iVar7 <= local_40; iVar7 = iVar7 + 1) {
        psVar6 = (short *)(*piVar1 + iVar7 * 0x40 + local_3c * 2);
        for (iVar4 = local_3c; iVar4 <= iVar8; iVar4 = iVar4 + 1) {
          sVar2 = *psVar6;
          psVar6 = psVar6 + 1;
          if (sVar2 != 0) {
            *param_2 = iVar5;
            local_4c = iVar5;
            goto LAB_0045fc8f;
          }
        }
      }
      piVar1 = piVar1 + 1;
    }
  }
LAB_0045fc8f:
  if (local_4c < local_48) {
    piVar1 = (int *)(iVar3 + local_48 * 4);
    for (iVar5 = local_48; iVar7 = local_44, local_4c <= iVar5; iVar5 = iVar5 + -1) {
      for (; iVar7 <= local_40; iVar7 = iVar7 + 1) {
        psVar6 = (short *)(*piVar1 + iVar7 * 0x40 + local_3c * 2);
        for (iVar4 = local_3c; iVar4 <= iVar8; iVar4 = iVar4 + 1) {
          sVar2 = *psVar6;
          psVar6 = psVar6 + 1;
          if (sVar2 != 0) {
            param_2[1] = iVar5;
            local_48 = iVar5;
            goto LAB_0045fd0e;
          }
        }
      }
      piVar1 = piVar1 + -1;
    }
  }
LAB_0045fd0e:
  iVar5 = local_44;
  if (local_44 < local_40) {
    for (; iVar5 <= local_40; iVar5 = iVar5 + 1) {
      piVar1 = (int *)(iVar3 + local_4c * 4);
      for (iVar7 = local_4c; iVar7 <= local_48; iVar7 = iVar7 + 1) {
        psVar6 = (short *)(*piVar1 + iVar5 * 0x40 + local_3c * 2);
        for (iVar4 = local_3c; iVar4 <= iVar8; iVar4 = iVar4 + 1) {
          sVar2 = *psVar6;
          psVar6 = psVar6 + 1;
          if (sVar2 != 0) {
            param_2[2] = iVar5;
            local_44 = iVar5;
            goto LAB_0045fd83;
          }
        }
        piVar1 = piVar1 + 1;
      }
    }
  }
LAB_0045fd83:
  iVar5 = local_40;
  if (local_44 < local_40) {
    for (; local_44 <= iVar5; iVar5 = iVar5 + -1) {
      piVar1 = (int *)(iVar3 + local_4c * 4);
      for (iVar7 = local_4c; iVar7 <= local_48; iVar7 = iVar7 + 1) {
        psVar6 = (short *)(*piVar1 + iVar5 * 0x40 + local_3c * 2);
        for (iVar4 = local_3c; iVar4 <= iVar8; iVar4 = iVar4 + 1) {
          sVar2 = *psVar6;
          psVar6 = psVar6 + 1;
          if (sVar2 != 0) {
            param_2[3] = iVar5;
            local_40 = iVar5;
            goto LAB_0045fdf8;
          }
        }
        piVar1 = piVar1 + 1;
      }
    }
  }
LAB_0045fdf8:
  iVar5 = local_3c;
  if (local_3c < iVar8) {
    for (; iVar5 <= iVar8; iVar5 = iVar5 + 1) {
      piVar1 = (int *)(iVar3 + local_4c * 4);
      for (iVar7 = local_4c; iVar7 <= local_48; iVar7 = iVar7 + 1) {
        psVar6 = (short *)(*piVar1 + local_44 * 0x40 + iVar5 * 2);
        for (iVar4 = local_44; iVar4 <= local_40; iVar4 = iVar4 + 1) {
          if (*psVar6 != 0) {
            param_2[4] = iVar5;
            local_3c = iVar5;
            goto LAB_0045fe67;
          }
          psVar6 = psVar6 + 0x20;
        }
        piVar1 = piVar1 + 1;
      }
    }
  }
LAB_0045fe67:
  iVar5 = iVar8;
  if (local_3c < iVar8) {
    for (; local_3c <= iVar5; iVar5 = iVar5 + -1) {
      piVar1 = (int *)(iVar3 + local_4c * 4);
      for (iVar7 = local_4c; iVar7 <= local_48; iVar7 = iVar7 + 1) {
        psVar6 = (short *)(*piVar1 + local_44 * 0x40 + iVar5 * 2);
        for (iVar4 = local_44; iVar4 <= local_40; iVar4 = iVar4 + 1) {
          if (*psVar6 != 0) {
            param_2[5] = iVar5;
            iVar8 = iVar5;
            goto LAB_0045fed6;
          }
          psVar6 = psVar6 + 0x20;
        }
        piVar1 = piVar1 + 1;
      }
    }
  }
LAB_0045fed6:
  iVar4 = (local_48 - local_4c) * 8;
  iVar5 = (iVar8 - local_3c) * 0x10;
  iVar7 = (local_40 - local_44) * 0xc;
  param_2[6] = iVar4 * iVar4 + iVar7 * iVar7 + iVar5 * iVar5;
  local_38 = 0;
  piVar1 = (int *)(iVar3 + local_4c * 4);
  for (; iVar3 = local_44, local_4c <= local_48; local_4c = local_4c + 1) {
    for (; iVar3 <= local_40; iVar3 = iVar3 + 1) {
      psVar6 = (short *)(*piVar1 + iVar3 * 0x40 + local_3c * 2);
      for (iVar5 = local_3c; iVar5 <= iVar8; iVar5 = iVar5 + 1) {
        if (*psVar6 != 0) {
          local_38 = local_38 + 1;
        }
        psVar6 = psVar6 + 1;
      }
    }
    piVar1 = piVar1 + 1;
  }
  param_2[7] = local_38;
  return;
}

