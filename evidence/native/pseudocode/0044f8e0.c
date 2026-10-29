// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0044f8e0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0044f8e0(int param_1,uint param_2,int param_3)

{
  int iVar1;
  float *pfVar2;
  uint uVar3;
  int iVar4;
  undefined8 uVar5;
  char *pcVar6;
  double dVar7;
  uint local_2c;
  float local_28;
  float local_24;
  float local_20;
  float local_1c;
  undefined1 local_18 [20];
  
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
          pfVar2 = &local_28;
          uVar5 = CONCAT44(*(undefined4 *)(param_1 + 0x1c),param_1 + 0x10);
          thunk_FUN_004988d0();
          thunk_FUN_004986e0(&local_28,pfVar2,uVar5);
          uVar5 = CONCAT44(&local_28,local_18);
          iVar4 = param_1;
          thunk_FUN_00498a30();
          thunk_FUN_004986e0(param_1,iVar4,uVar5);
          thunk_FUN_00498340(local_18,param_1);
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
        local_2c = param_2;
        do {
          thunk_FUN_0042ebd0();
          dVar7 = (double)*(float *)(iVar4 + 0xc);
          pcVar6 = s_angle___12f_004d4b54;
          thunk_FUN_0042ebd0();
          thunk_FUN_004988d0(&local_28,iVar4,*(undefined4 *)(iVar4 + 0xc),pcVar6,dVar7);
          thunk_FUN_0042ebd0();
          thunk_FUN_0042ebd0(s_relative___12f___12f___12f___12f_004d4b2c,(double)local_28,
                             (double)local_24,(double)local_20,(double)local_1c);
          iVar1 = iVar4 + -0x10;
          thunk_FUN_00498a30(iVar1,local_18,&local_28);
          thunk_FUN_004986e0(iVar1);
          thunk_FUN_00498340(local_18,iVar1);
          thunk_FUN_00498340(&local_28,iVar1);
          thunk_FUN_0042ebd0(s_absolute___12f___12f___12f___12f_004d4b04,(double)local_28,
                             (double)local_24,(double)local_20,(double)local_1c);
          iVar4 = iVar4 + 0x58;
          local_2c = local_2c - 1;
        } while (local_2c != 0);
      }
      if (1 < param_2) {
        thunk_FUN_0044f3f0();
        if (1 < param_2 - 1) {
          local_2c = param_2 - 2;
          do {
            thunk_FUN_0044f3f0();
            local_2c = local_2c + -1;
          } while (local_2c != 0);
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


