// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0040215d

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00457bf0(char *param_1,int param_2,int param_3,float param_4,undefined4 param_5,
                       int param_6,undefined4 param_7,char param_8,char param_9)

{
  char cVar1;
  float fVar2;
  float fVar3;
  bool bVar4;
  float fVar5;
  uint uVar6;
  char *pcVar7;
  int iVar8;
  uint uVar9;
  int iVar10;
  int iStack_30;
  uint uStack_2c;
  
  cVar1 = *param_1;
  do {
    if (cVar1 == '\0') {
      return;
    }
    while (cVar1 == '|') {
      pcVar7 = param_1 + 1;
      param_1 = param_1 + 1;
      cVar1 = *pcVar7;
    }
    if (*param_1 == '\0') {
      return;
    }
    uVar9 = 0xffffffff;
    uVar6 = 0;
    pcVar7 = param_1;
    do {
      if (uVar9 == 0) break;
      uVar9 = uVar9 - 1;
      cVar1 = *pcVar7;
      pcVar7 = pcVar7 + 1;
    } while (cVar1 != '\0');
    uVar9 = ~uVar9 - 1;
    uStack_2c = uVar9;
    if (uVar9 != 0) {
      do {
        uStack_2c = uVar6;
        if (param_1[uVar6] == '|') break;
        uVar6 = uVar6 + 1;
        uStack_2c = uVar9;
      } while (uVar6 < uVar9);
    }
    if (param_6 == 1) {
      iStack_30 = param_2;
    }
    else if ((param_6 == 0) || (param_6 == 2)) {
      iVar10 = 0;
      uVar6 = 0;
      if (uStack_2c != 0) {
        do {
          iVar10 = (int)param_1[uVar6];
          pcVar7 = _strchr(&DAT_004d5d54,iVar10);
          if (pcVar7 == (char *)0x0) {
            iVar8 = FUN_004b4ce5(iVar10);
            pcVar7 = _strchr(&DAT_004d5d54,iVar8);
            if (pcVar7 == (char *)0x0) {
              if (param_8 != '\0') {
                thunk_FUN_0042ec60(s_Font___c___0x_02X__not_loaded_004d5dc0,iVar10,iVar10);
              }
              _strchr(&DAT_004d5d54,0x20);
            }
          }
          if (param_9 != '\0') {
            FUN_004b3340(param_1[uVar6]);
          }
          iVar10 = __ftol();
          uVar6 = uVar6 + 1;
        } while (uVar6 < uStack_2c);
      }
      if (param_6 != 2) {
        iVar10 = iVar10 / 2;
      }
      iStack_30 = param_2 - iVar10;
    }
    uVar6 = 0;
    if (uStack_2c != 0) {
      do {
        iVar10 = (int)param_1[uVar6];
        pcVar7 = _strchr(&DAT_004d5d54,iVar10);
        if (pcVar7 == (char *)0x0) {
          iVar8 = FUN_004b4ce5(iVar10);
          pcVar7 = _strchr(&DAT_004d5d54,iVar8);
          if (pcVar7 == (char *)0x0) {
            if (param_8 != '\0') {
              thunk_FUN_0042ec60(s_Font___c___0x_02X__not_loaded_004d5dc0,iVar10,iVar10);
            }
            pcVar7 = _strchr(&DAT_004d5d54,0x20);
            pcVar7 = pcVar7 + -0x4d5d54;
          }
          else {
            pcVar7 = pcVar7 + -0x4d5d54;
          }
        }
        else {
          pcVar7 = pcVar7 + -0x4d5d54;
        }
        if ((param_9 == '\0') || (iVar10 = FUN_004b3340(param_1[uVar6]), iVar10 == 0)) {
          bVar4 = false;
        }
        else {
          bVar4 = true;
        }
        if (param_1[uVar6] != ' ') {
          fVar2 = (float)(uint)((int)((ZEXT48(pcVar7) % 0x19) % 5) * 0x30) * _DAT_004c73a4;
          fVar3 = (float)(uint)((int)((ZEXT48(pcVar7) % 0x19) / 5) * 0x30) * _DAT_004c73a4;
          if (bVar4) {
            fVar5 = (float)(0x20 - (&DAT_0055ab3c)[(int)pcVar7]) * param_4 * _DAT_004c714c +
                    (float)iStack_30;
          }
          else {
            fVar5 = (float)iStack_30;
          }
          iVar10 = __ftol(param_7,*(undefined4 *)(&DAT_0055ab24 + ((uint)pcVar7 / 0x19) * 4),fVar2,
                          fVar3,(float)((&DAT_0055ab3c)[(int)pcVar7] + 2) * _DAT_004c73a4 + fVar2,
                          fVar3 + _DAT_004c7770);
          iVar10 = __ftol((float)iVar10);
          thunk_FUN_00493ab0(fVar5,(float)param_3,(float)iVar10);
        }
        iStack_30 = __ftol();
        uVar6 = uVar6 + 1;
      } while (uVar6 < uStack_2c);
    }
    param_1 = param_1 + uStack_2c;
    param_3 = __ftol();
    cVar1 = *param_1;
  } while( true );
}


