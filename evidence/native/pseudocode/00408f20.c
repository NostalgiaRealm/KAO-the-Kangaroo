// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00408f20

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00408f20(undefined4 *param_1,undefined4 param_2,float param_3)

{
  uint uVar1;
  float fVar2;
  float fVar3;
  uint uVar4;
  uint uVar5;
  undefined4 uVar6;
  float local_6c;
  float local_68;
  float local_64;
  float local_60;
  float local_5c;
  float local_58;
  float local_54;
  float local_50;
  float local_4c;
  undefined4 local_48;
  short local_44;
  short local_42;
  short local_40;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_4;
  
  if (param_1[0x13] != 0) {
    fVar3 = (float)_DAT_004c7140;
    local_42 = (*(short *)(param_1 + 6) + 0x1000) * 8;
    local_40 = *(short *)(param_1 + 7) << 3;
    local_44 = *(short *)(param_1 + 5) << 3;
    local_10 = param_1[3];
    local_c = param_1[4];
    local_14 = param_1[2];
    local_4 = param_1[8];
    local_48 = 0x24;
    uVar4 = thunk_FUN_0043c500(*param_1,param_1[0xf]);
    uVar1 = param_1[0x10];
    uVar5 = thunk_FUN_0043c500(*param_1,param_1[0xc]);
    fVar2 = (float)(int)((uint)param_1[0xd] % uVar5) + param_3 * fVar3;
    fVar3 = (float)(int)(uVar1 % uVar4) + param_3 * fVar3;
    uVar6 = __ftol(param_1[0x13] << 2,&local_48);
    thunk_FUN_0043c6c0(*param_1,&local_6c,param_2,param_1[0xf],fVar3,param_1[0xc],fVar2,uVar6);
    local_6c = (local_60 + local_6c + local_54) * _DAT_004c7138;
    local_68 = (local_50 + local_5c + local_68) * _DAT_004c7138;
    param_1[0x5e] = local_6c;
    local_64 = (local_4c + local_58 + local_64) * _DAT_004c7138;
    param_1[0x5f] = local_68;
    param_1[0x60] = local_64;
    param_1[0x61] = local_6c + (float)param_1[0x7e];
    param_1[0x62] = local_68 + (float)param_1[0x7f];
    param_1[99] = local_64 + (float)param_1[0x80];
    param_1[100] = local_6c + (float)param_1[0x81];
    param_1[0x65] = local_68 + (float)param_1[0x82];
    param_1[0x66] = local_64 + (float)param_1[0x83];
    uVar6 = __ftol(param_1[0x13] << 2,&local_48);
    thunk_FUN_0043c6c0(*param_1,&local_6c,param_2,param_1[0xf],fVar3,param_1[0xc],fVar2,uVar6);
    param_1[0x67] =
         (local_4c - local_64) * (local_5c - local_68) -
         (local_50 - local_68) * (local_58 - local_64);
    param_1[0x68] =
         (local_54 - local_6c) * (local_58 - local_64) -
         (local_4c - local_64) * (local_60 - local_6c);
    param_1[0x69] =
         (local_50 - local_68) * (local_60 - local_6c) -
         (local_54 - local_6c) * (local_5c - local_68);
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


