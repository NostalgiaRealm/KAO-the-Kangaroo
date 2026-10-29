// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00402522

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00408f20(undefined4 *param_1,undefined4 param_2,float param_3)

{
  uint uVar1;
  float fVar2;
  float fVar3;
  uint uVar4;
  uint uVar5;
  undefined4 uVar6;
  float fStack_6c;
  float fStack_68;
  float fStack_64;
  float fStack_60;
  float fStack_5c;
  float fStack_58;
  float fStack_54;
  float fStack_50;
  float fStack_4c;
  undefined4 uStack_48;
  short sStack_44;
  short sStack_42;
  short sStack_40;
  undefined4 uStack_14;
  undefined4 uStack_10;
  undefined4 uStack_c;
  undefined4 uStack_4;
  
  if (param_1[0x13] != 0) {
    fVar3 = (float)_DAT_004c7140;
    sStack_42 = (*(short *)(param_1 + 6) + 0x1000) * 8;
    sStack_40 = *(short *)(param_1 + 7) << 3;
    sStack_44 = *(short *)(param_1 + 5) << 3;
    uStack_10 = param_1[3];
    uStack_c = param_1[4];
    uStack_14 = param_1[2];
    uStack_4 = param_1[8];
    uStack_48 = 0x24;
    uVar4 = thunk_FUN_0043c500(*param_1,param_1[0xf]);
    uVar1 = param_1[0x10];
    uVar5 = thunk_FUN_0043c500(*param_1,param_1[0xc]);
    fVar2 = (float)(int)((uint)param_1[0xd] % uVar5) + param_3 * fVar3;
    fVar3 = (float)(int)(uVar1 % uVar4) + param_3 * fVar3;
    uVar6 = __ftol(param_1[0x13] << 2,&uStack_48);
    thunk_FUN_0043c6c0(*param_1,&fStack_6c,param_2,param_1[0xf],fVar3,param_1[0xc],fVar2,uVar6);
    fStack_6c = (fStack_60 + fStack_6c + fStack_54) * _DAT_004c7138;
    fStack_68 = (fStack_50 + fStack_5c + fStack_68) * _DAT_004c7138;
    param_1[0x5e] = fStack_6c;
    fStack_64 = (fStack_4c + fStack_58 + fStack_64) * _DAT_004c7138;
    param_1[0x5f] = fStack_68;
    param_1[0x60] = fStack_64;
    param_1[0x61] = fStack_6c + (float)param_1[0x7e];
    param_1[0x62] = fStack_68 + (float)param_1[0x7f];
    param_1[99] = fStack_64 + (float)param_1[0x80];
    param_1[100] = fStack_6c + (float)param_1[0x81];
    param_1[0x65] = fStack_68 + (float)param_1[0x82];
    param_1[0x66] = fStack_64 + (float)param_1[0x83];
    uVar6 = __ftol(param_1[0x13] << 2,&uStack_48);
    thunk_FUN_0043c6c0(*param_1,&fStack_6c,param_2,param_1[0xf],fVar3,param_1[0xc],fVar2,uVar6);
    param_1[0x67] =
         (fStack_4c - fStack_64) * (fStack_5c - fStack_68) -
         (fStack_50 - fStack_68) * (fStack_58 - fStack_64);
    param_1[0x68] =
         (fStack_54 - fStack_6c) * (fStack_58 - fStack_64) -
         (fStack_4c - fStack_64) * (fStack_60 - fStack_6c);
    param_1[0x69] =
         (fStack_50 - fStack_68) * (fStack_60 - fStack_6c) -
         (fStack_54 - fStack_6c) * (fStack_5c - fStack_68);
    fVar2 = SQRT((float)param_1[0x69] * (float)param_1[0x69] +
                 (float)param_1[0x68] * (float)param_1[0x68] +
                 (float)param_1[0x67] * (float)param_1[0x67]);
    if (_DAT_004c7084 < fVar2) {
      fVar2 = _DAT_004c707c / fVar2;
      param_1[0x67] = fVar2 * (float)param_1[0x67];
      param_1[0x68] = fVar2 * (float)param_1[0x68];
      param_1[0x69] = fVar2 * (float)param_1[0x69];
    }
    param_1[0x67] = (float)param_1[0x67] * _DAT_004c70e0;
    param_1[0x68] = (float)param_1[0x68] * _DAT_004c70e0;
    param_1[0x69] = (float)param_1[0x69] * _DAT_004c70e0;
    param_1[0x67] = (float)param_1[0x5e] + (float)param_1[0x67];
    param_1[0x68] = (float)param_1[0x5f] + (float)param_1[0x68];
    param_1[0x69] = (float)param_1[0x60] + (float)param_1[0x69];
    return;
  }
  thunk_FUN_00408a40(param_1,param_2,param_3 * (float)_DAT_004c7140);
  return;
}


