/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000104b thunk_FUN_100051f0
 * Signature and identifiers may be inferred. Body: 1000104b-1000104f
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl thunk_FUN_100051f0(float param_1,int param_2)

{
  undefined4 *puVar1;
  float fVar2;
  uint uVar3;
  uint uVar4;
  char *pcVar5;
  uint *puVar6;
  uint *puVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  undefined4 uStack_14;
  int iStack_10;
  
  if (DAT_100de168 == 0) {
    if (param_2 < 0) {
      param_2 = -param_2;
      uStack_14 = 5;
    }
    else {
      uStack_14 = 6;
    }
    if (0 < param_2) {
      puVar7 = &DAT_100de194;
      iVar10 = (int)&DAT_100de190 - (int)param_1;
      puVar6 = (uint *)((int)param_1 + 0x18);
      iVar8 = (int)&DAT_100de194 - (int)param_1;
      iStack_10 = param_2;
      do {
        puVar7[-1] = puVar6[-6];
        *puVar7 = puVar6[-5];
        fVar2 = (float)puVar6[-3] * 16.0 + _DAT_100de140;
        puVar7[1] = (uint)fVar2;
        puVar7[2] = (uint)fVar2;
        *(uint *)(iVar10 + (int)puVar6) = puVar6[-2];
        *(uint *)(iVar8 + (int)puVar6) = puVar6[-1];
        fVar2 = (float)puVar6[-4];
        if ((DAT_100de160 == 0) || (fVar2 < _DAT_100de994)) {
          iVar9 = 0xff;
        }
        else if (fVar2 <= _DAT_1001e468) {
          DAT_100deeb8 = (int)ROUND((fVar2 - _DAT_100de994) * _DAT_100de990);
          iVar9 = 0xff - DAT_100deeb8;
        }
        else {
          iVar9 = 0;
        }
        uVar3 = *puVar6;
        if (DAT_100de158 == 1) {
          param_1 = (float)(uVar3 >> 0x18) * 0.003921569;
          if (iVar9 < 0x40) {
            param_1 = (float)iVar9 * 0.015625 * param_1;
          }
          _DAT_100deec8 = (uint)ROUND((float)(uVar3 >> 0x10 & 0xff) * param_1 - _DAT_1001e530);
          uVar3 = _DAT_100deec8;
          _DAT_100deec8 = (uint)ROUND((float)(*puVar6 >> 8 & 0xff) * param_1 - _DAT_1001e530);
          uVar4 = _DAT_100deec8;
          _DAT_100deec8 = (uint)ROUND((float)(*puVar6 & 0xff) * param_1 - _DAT_1001e530);
          puVar7[3] = ((uVar3 & 0xff | 0xffffff00) << 8 | uVar4 & 0xff) << 8 | _DAT_100deec8 & 0xff;
        }
        else {
          puVar7[3] = uVar3;
          puVar7[4] = iVar9 << 0x18;
        }
        puVar7 = puVar7 + 8;
        puVar6 = puVar6 + 8;
        iStack_10 = iStack_10 + -1;
      } while (iStack_10 != 0);
    }
    DAT_100de170 = DAT_100de170 + -2 + param_2;
    iVar8 = (**(code **)(*DAT_100bed48 + 0x70))
                      (DAT_100bed48,uStack_14,0x1c4,&DAT_100de190,param_2,
                       -(DAT_100de15c != 0) & 4U | 0x18);
    if (iVar8 != 0) {
      puVar1 = (undefined4 *)(DAT_100de130 + 0xc);
      pcVar5 = thunk_FUN_10003470(iVar8);
      (*(code *)*puVar1)(s__d3d_DrawPrim_Strip_Fan_error____1001e533 + 1,pcVar5);
    }
  }
  return;
}

