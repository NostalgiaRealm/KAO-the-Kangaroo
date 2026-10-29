// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 0046c3b0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0046c3b0(float *param_1,int param_2)

{
  float fVar1;
  float fVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined3 uVar8;
  undefined3 extraout_var;
  float *pfVar6;
  int iVar7;
  int iVar9;
  int iVar10;
  float10 fVar11;
  float10 fVar12;
  float local_314;
  float fStack_310;
  undefined4 uStack_30c;
  float local_308;
  undefined4 uStack_304;
  float fStack_300;
  undefined4 uStack_2fc;
  float fStack_2f8;
  undefined4 uStack_2f4;
  float fStack_2f0;
  float local_2ec;
  float local_2e8;
  float local_2e4;
  undefined1 auStack_2e0 [64];
  undefined4 local_2a0;
  undefined2 local_29c;
  undefined2 local_29a;
  undefined2 local_298;
  float local_26c;
  float local_268;
  float local_264;
  float local_25c;
  undefined1 auStack_258 [64];
  undefined1 auStack_218 [64];
  undefined1 auStack_1d8 [64];
  undefined1 auStack_198 [64];
  undefined1 auStack_158 [64];
  undefined1 auStack_118 [64];
  undefined1 auStack_d8 [72];
  undefined1 auStack_90 [72];
  undefined1 auStack_48 [72];
  
  if (param_2 == 0) {
    DAT_00578d80 = 0;
  }
  if (*(char *)(param_1 + 0xc) != '\0') {
    _DAT_00566010 = _DAT_004c707c;
    if (DAT_005660c0 == 2) {
      local_308 = (float)(DAT_00566a2c - DAT_00565a7c);
      _DAT_00566010 = (float)(int)local_308 / (float)DAT_00566a2c;
    }
    local_29c = *(undefined2 *)(param_1 + 5);
    local_29a = *(undefined2 *)(param_1 + 4);
    local_298 = *(undefined2 *)((int)param_1 + 0x12);
    local_26c = param_1[1];
    local_2a0 = 0x12;
    local_268 = param_1[2];
    local_264 = param_1[3];
    local_25c = _DAT_00566010;
    if (param_2 == 0) {
      if (param_1[0xb] == 0.0) {
        local_314 = param_1[8];
        fVar11 = (float10)(uint)*param_1 * (float10)_DAT_004c7140;
        local_2ec = (float)(uint)param_1[6];
        local_2e4 = (float)(uint)local_314;
      }
      else {
        fVar12 = (float10)(uint)*param_1 * (float10)_DAT_004c7140;
        local_314 = param_1[8];
        fVar11 = ((float10)(uint)param_1[10] + fVar12) / (float10)(int)param_1[0xb];
        local_2ec = (float)((float10)(uint)param_1[6] + fVar12);
        local_2e4 = (float)((float10)(uint)local_314 + fVar12);
      }
      local_2e8 = (float)fVar11;
      fStack_310 = 0.0;
      (*DAT_005ccda8)(5,-(*(char *)(param_1 + 0xc) != -1) & 2);
      thunk_FUN_004173b0(&DAT_005660d0,*(undefined1 *)(param_1 + 0xc));
      thunk_FUN_004112c0(&DAT_005660d0,param_1[7],local_2ec,param_1[9],local_2e4,local_2e8);
      if (*(char *)((int)param_1 + 0x33) != '\0') {
        local_314 = *param_1;
        fStack_300 = param_1[0xf];
        fStack_310 = 0.0;
        thunk_FUN_004116a0(&DAT_005660d0,DAT_005658e4,DAT_0056594c,fStack_300,DAT_0056594c,
                           fStack_300 + _DAT_004c707c,
                           (float)((float10)(uint)local_314 * (float10)_DAT_004c7140),1);
        local_314 = *param_1;
        fStack_300 = param_1[0xf];
        fStack_310 = 0.0;
        thunk_FUN_004116a0(&DAT_005660d0,DAT_005658e8,DAT_0056594c,fStack_300,DAT_0056594c,
                           fStack_300 + _DAT_004c707c,
                           (float)((float10)(uint)local_314 * (float10)_DAT_004c7140),1);
      }
      if (*(char *)((int)param_1 + 0x32) != '\0') {
        fStack_310 = param_1[0xe];
        local_314 = 0.0;
        uStack_30c = 0;
        thunk_FUN_00415b70(&DAT_005660d0,DAT_00565a30,&local_314,1);
      }
      if (*(char *)((int)param_1 + 0x31) != '\0') {
        thunk_FUN_0042dc50(auStack_2e0,&local_2a0);
        thunk_FUN_0042db20(auStack_258,param_1[0xd]);
        thunk_FUN_0042cbd0(auStack_2e0,auStack_2e0,auStack_258);
        thunk_FUN_0042dc00(auStack_48,auStack_2e0);
        thunk_FUN_00411970(&DAT_005660d0,auStack_48,1,3);
      }
      DAT_00578d80 = thunk_FUN_00411970(&DAT_005660d0,&local_2a0,0,3);
      if (DAT_0055acfc != 0) {
        fVar1 = param_1[7];
        fVar2 = param_1[9];
        fStack_2f0 = (float)(fVar1 == DAT_00565934);
        local_314 = (float)(fVar2 == DAT_00565934);
        if (param_1[0xb] == 0.0) {
          local_308 = (float)((float10)(uint)*param_1 * (float10)_DAT_004c7140);
          if (fVar1 == DAT_00565934) {
            fVar1 = param_1[6];
          }
          else {
            fVar1 = 0.0;
          }
          uStack_2fc = 0;
          fStack_300 = (float)(uint)fVar1;
          if (fVar2 == DAT_00565934) {
            fVar1 = param_1[8];
          }
          else {
            fVar1 = 0.0;
          }
          uStack_2f4 = 0;
          fStack_2f8 = (float)(uint)fVar1;
        }
        else {
          fVar12 = (float10)(uint)*param_1 * (float10)_DAT_004c7140;
          local_308 = (float)(((float10)(uint)param_1[10] + fVar12) / (float10)(int)param_1[0xb]);
          if (fVar1 == DAT_00565934) {
            uStack_2fc = 0;
            fStack_300 = (float)((float10)(uint)param_1[6] + fVar12);
          }
          else {
            fStack_300 = 0.0;
          }
          if (fVar2 == DAT_00565934) {
            uStack_2f4 = 0;
            fStack_2f8 = (float)((float10)(uint)param_1[8] + fVar12);
          }
          else {
            fStack_2f8 = 0.0;
          }
        }
        uStack_304 = 0;
        (*DAT_005ccda8)(5,2);
        thunk_FUN_004173b0(&DAT_00565c80,*(undefined1 *)(param_1 + 0xc));
        fVar2 = DAT_00565934;
        fVar1 = DAT_00565934;
        if (fStack_2f0 == _DAT_004c7084) {
          fVar2 = 2.8026e-45;
          fVar1 = DAT_00566c70;
        }
        thunk_FUN_00416de0(&DAT_005660d0,auStack_218,fVar2,0,fVar1,0,0,DAT_00565a30);
        thunk_FUN_00416de0(&DAT_005660d0,auStack_198,param_1[7],local_2ec,param_1[9],local_2e4,
                           local_2e8,DAT_00565a30);
        thunk_FUN_0042e030(auStack_1d8,auStack_218);
        thunk_FUN_0042dc50(auStack_2e0,&local_2a0);
        thunk_FUN_0042cbd0(auStack_258,auStack_1d8,auStack_198);
        thunk_FUN_0042cbd0(auStack_2e0,auStack_258,auStack_2e0);
        thunk_FUN_0042dc00(auStack_d8,auStack_2e0);
        uVar3 = __ftol();
        uVar4 = __ftol();
        fVar1 = local_308;
        uVar5 = thunk_FUN_00413a60(&DAT_00565c80,uVar4,fStack_300,uVar3,fStack_2f8,local_308,
                                   auStack_d8,0,3);
        uVar8 = (undefined3)((uint)uVar5 >> 8);
        if (*(char *)((int)param_1 + 0x31) != '\0') {
          thunk_FUN_0042db20(auStack_118,param_1[0xd]);
          thunk_FUN_0042cbd0(auStack_158,auStack_2e0,auStack_118);
          thunk_FUN_0042dc00(auStack_90,auStack_158);
          thunk_FUN_00413a60(&DAT_00565c80,uVar4,fStack_300,uVar3,fStack_2f8,fVar1,auStack_90,1,3);
          uVar8 = extraout_var;
        }
        thunk_FUN_004173b0(&DAT_00565ef8,CONCAT31(uVar8,*(undefined1 *)(param_1 + 0xc)));
        fVar2 = DAT_00565934;
        if (fStack_2f0 == _DAT_004c7084) {
          fVar2 = DAT_00566c70;
        }
        thunk_FUN_00416de0(&DAT_005660d0,auStack_218,fVar2,0,fVar2,0,0,DAT_00566194);
        thunk_FUN_00416de0(&DAT_005660d0,auStack_198,param_1[7],local_2ec,param_1[9],local_2e4,
                           local_2e8,DAT_00566194);
        thunk_FUN_0042e030(auStack_1d8,auStack_218);
        thunk_FUN_0042dc50(auStack_2e0,&local_2a0);
        thunk_FUN_0042cbd0(auStack_258,auStack_1d8,auStack_198);
        thunk_FUN_0042cbd0(auStack_2e0,auStack_258,auStack_2e0);
        thunk_FUN_0042dc00(auStack_d8,auStack_2e0);
        thunk_FUN_00413a60(&DAT_00565ef8,uVar4,fStack_300,uVar3,fStack_2f8,fVar1,auStack_d8,0,3);
        if (*(char *)((int)param_1 + 0x31) != '\0') {
          thunk_FUN_0042db20(auStack_158,param_1[0xd]);
          thunk_FUN_0042cbd0(auStack_118,auStack_2e0,auStack_158);
          thunk_FUN_0042dc00(auStack_90,auStack_118);
          thunk_FUN_00413a60(&DAT_00565ef8,uVar4,fStack_300,uVar3,fStack_2f8,fVar1,auStack_90,1,3);
        }
      }
      iVar9 = 0;
      if (0 < DAT_00566a20) {
        pfVar6 = (float *)&DAT_005668c8;
        while (param_1[9] != *pfVar6) {
          iVar9 = iVar9 + 1;
          pfVar6 = pfVar6 + 3;
          if (DAT_00566a20 <= iVar9) {
            return;
          }
        }
        iVar9 = (int)param_1[8] - (int)pfVar6[2];
        if (((-1 < iVar9) && (fVar1 = pfVar6[1], fVar1 != 0.0)) &&
           (iVar7 = thunk_FUN_00413dd0(fVar1,0), iVar9 < iVar7)) {
          iVar10 = iVar9 + 1;
          if (iVar10 == iVar7) {
            iVar10 = iVar7 + -1;
          }
          local_314 = *param_1;
          fStack_310 = 0.0;
          local_308 = (float)((float10)(uint)local_314 * (float10)_DAT_004c7140);
          (*DAT_005ccda8)(5,-(*(char *)(param_1 + 0xc) != -1) & 2);
          thunk_FUN_004173b0(fVar1,*(undefined1 *)(param_1 + 0xc));
          thunk_FUN_004136d0(fVar1,0,iVar9,0,iVar10,local_308,&local_2a0,0,3);
          if (*(char *)((int)param_1 + 0x31) != '\0') {
            thunk_FUN_004136d0(fVar1,0,iVar9,0,iVar10,local_308,auStack_48,1,3);
          }
        }
      }
    }
    else if (((param_2 == 1) && (*(char *)(param_1 + 0xc) != -1)) && (0 < DAT_004daad0)) {
      DAT_00578e20 = 1;
      uVar3 = thunk_FUN_00415b30(&DAT_005660d0);
      (*DAT_005ccda8)(5,2);
      thunk_FUN_004173d0(&DAT_005660d0,0xff,0,0);
      thunk_FUN_00415c80(&DAT_005660d0,1);
      thunk_FUN_004173b0(&DAT_005660d0,-1 - *(char *)(param_1 + 0xc));
      thunk_FUN_00415af0(&DAT_005660d0,0);
      local_25c = 1.0;
      thunk_FUN_00411970(&DAT_005660d0,&local_2a0,0,3);
      thunk_FUN_00415c80(&DAT_005660d0,0);
      thunk_FUN_004173d0(&DAT_005660d0,0xff,0xff,0xff);
      thunk_FUN_00415af0(&DAT_005660d0,uVar3);
      DAT_00578e20 = 0;
      return;
    }
  }
  return;
}


