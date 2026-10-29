/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004018ca thunk_FUN_00466de0
 * Signature and identifiers may be inferred. Body: 004018ca-004018ce
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int thunk_FUN_00466de0(undefined4 param_1,int param_2)

{
  float fVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  float fVar4;
  byte *pbVar5;
  int iVar6;
  
  pbVar5 = DAT_00565aac;
  if (DAT_00565aac != (byte *)0x0) {
    if ((*DAT_00565aac & 1) == 0) {
      fVar4 = _DAT_005661c4 * (DAT_00578d24 - _DAT_0056601c) +
              _DAT_005661cc * (DAT_00578d2c - _DAT_00566024);
      if (fVar4 < _DAT_00578db8) {
        return 1;
      }
      fVar1 = *(float *)(DAT_00565aac + 0x120);
      uVar2 = *(undefined4 *)(DAT_00565aac + 0x124);
      uVar3 = *(undefined4 *)(DAT_00565aac + 0x128);
      *(float *)(DAT_00565aac + 0x120) = _DAT_005661c4 * fVar4 + _DAT_005658f0;
      *(float *)(pbVar5 + 0x124) = _DAT_005661c8 * fVar4 + _DAT_005658f4;
      *(float *)(pbVar5 + 0x128) = _DAT_005661cc * fVar4 + _DAT_005658f8;
      (**(code **)(DAT_00565aac + 0x20))(DAT_00565aac,1);
      iVar6 = thunk_FUN_00424840(DAT_00565aac,0,1);
      pbVar5 = DAT_00565aac;
      if ((iVar6 == 0) && (param_2 == 0)) {
        _DAT_00578db8 = fVar4;
        return 0;
      }
      *(float *)(DAT_00565aac + 0x120) = fVar1;
      *(undefined4 *)(pbVar5 + 0x124) = uVar2;
      *(undefined4 *)(pbVar5 + 0x128) = uVar3;
      (**(code **)(DAT_00565aac + 0x20))(DAT_00565aac,1);
      return iVar6;
    }
    DAT_00565aac = (byte *)0x0;
  }
  return 0;
}

