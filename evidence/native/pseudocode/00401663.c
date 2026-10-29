// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00401663

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0044f8e0(int param_1,uint param_2,int param_3)

{
  int iVar1;
  float *pfVar2;
  uint uVar3;
  int iVar4;
  undefined8 uVar5;
  char *pcVar6;
  double dVar7;
  uint uStack_2c;
  float fStack_28;
  float fStack_24;
  float fStack_20;
  float fStack_1c;
  undefined1 auStack_18 [20];
  
  if (param_2 != 0) {
    pfVar2 = (float *)(param_1 + 0x1c);
    uVar3 = param_2;
    do {
      if (pfVar2[1] < _DAT_004c7084) {
        pfVar2[1] = -pfVar2[1];
        pfVar2[-2] = -pfVar2[-2];
        pfVar2[-1] = -pfVar2[-1];
        *pfVar2 = -*pfVar2;
      }
      pfVar2[1] = pfVar2[1] * (float)_DAT_004c7730;
      pfVar2 = pfVar2 + 0x16;
      uVar3 = uVar3 - 1;
    } while (uVar3 != 0);
    if (param_3 == 0) {
      thunk_FUN_00498370();
      if (param_2 != 0) {
        param_1 = param_1 + 4;
        do {
          pfVar2 = &fStack_28;
          uVar5 = CONCAT44(*(undefined4 *)(param_1 + 0x1c),param_1 + 0x10);
          thunk_FUN_004988d0();
          thunk_FUN_004986e0(&fStack_28,pfVar2,uVar5);
          uVar5 = CONCAT44(&fStack_28,auStack_18);
          iVar4 = param_1;
          thunk_FUN_00498a30();
          thunk_FUN_004986e0(param_1,iVar4,uVar5);
          thunk_FUN_00498340(auStack_18,param_1);
          param_1 = param_1 + 0x58;
          param_2 = param_2 - 1;
        } while (param_2 != 0);
        return;
      }
    }
    else {
      thunk_FUN_00498370();
      if (param_2 != 0) {
        iVar4 = param_1 + 0x14;
        uStack_2c = param_2;
        do {
          thunk_FUN_0042ebd0();
          dVar7 = (double)*(float *)(iVar4 + 0xc);
          pcVar6 = s_angle___12f_004d4b54;
          thunk_FUN_0042ebd0();
          thunk_FUN_004988d0(&fStack_28,iVar4,*(undefined4 *)(iVar4 + 0xc),pcVar6,dVar7);
          thunk_FUN_0042ebd0();
          thunk_FUN_0042ebd0(s_relative___12f___12f___12f___12f_004d4b2c,(double)fStack_28,
                             (double)fStack_24,(double)fStack_20,(double)fStack_1c);
          iVar1 = iVar4 + -0x10;
          thunk_FUN_00498a30(iVar1,auStack_18,&fStack_28);
          thunk_FUN_004986e0(iVar1);
          thunk_FUN_00498340(auStack_18,iVar1);
          thunk_FUN_00498340(&fStack_28,iVar1);
          thunk_FUN_0042ebd0(s_absolute___12f___12f___12f___12f_004d4b04,(double)fStack_28,
                             (double)fStack_24,(double)fStack_20,(double)fStack_1c);
          iVar4 = iVar4 + 0x58;
          uStack_2c = uStack_2c - 1;
        } while (uStack_2c != 0);
      }
      if (1 < param_2) {
        thunk_FUN_0044f3f0();
        if (1 < param_2 - 1) {
          uStack_2c = param_2 - 2;
          do {
            thunk_FUN_0044f3f0();
            uStack_2c = uStack_2c + -1;
          } while (uStack_2c != 0);
        }
        thunk_FUN_0044f3f0();
        return;
      }
      thunk_FUN_004983d0();
      thunk_FUN_004983d0(param_1 + 0x34);
    }
  }
  return;
}


