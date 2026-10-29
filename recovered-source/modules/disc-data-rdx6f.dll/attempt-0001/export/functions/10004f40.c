/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 10004f40 FUN_10004f40
 * Signature and identifiers may be inferred. Body: 10004f40-10005161
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl FUN_10004f40(int param_1,int param_2)

{
  undefined4 *puVar1;
  float fVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  char *pcVar6;
  uint *puVar7;
  uint *puVar8;
  int local_c;
  
  if (DAT_100de168 == 0) {
    if (0 < param_2) {
      puVar8 = &DAT_100de19c;
      puVar7 = (uint *)(param_1 + 0x18);
      local_c = param_2;
      do {
        puVar8[-1] = puVar7[-6];
        *puVar8 = puVar7[-5];
        fVar2 = (float)puVar7[-3] * 16.0 + _DAT_100de140;
        puVar8[1] = (uint)fVar2;
        puVar8[2] = (uint)fVar2;
        *(uint *)(((int)&DAT_100de198 - param_1) + (int)puVar7) = puVar7[-2];
        *(uint *)(((int)&DAT_100de19c - param_1) + (int)puVar7) = puVar7[-1];
        puVar8[3] = *puVar7;
        fVar2 = (float)puVar7[-4];
        if ((DAT_100de160 == 0) || (fVar2 < _DAT_100de99c)) {
          iVar5 = 0xff;
        }
        else if (fVar2 <= _DAT_1001e468) {
          DAT_100deec0 = (int)ROUND((fVar2 - _DAT_100de99c) * _DAT_100de998);
          iVar5 = 0xff - DAT_100deec0;
        }
        else {
          iVar5 = 0;
        }
        if (DAT_100de158 == 1) {
          fVar2 = (float)(*puVar7 >> 0x18) * 0.003921569;
          DAT_100deed0 = (uint)ROUND((float)(*puVar7 >> 0x10 & 0xff) * fVar2 - _DAT_1001e530);
          uVar3 = DAT_100deed0;
          DAT_100deed0 = (uint)ROUND((float)(*puVar7 >> 8 & 0xff) * fVar2 - _DAT_1001e530);
          uVar4 = DAT_100deed0;
          DAT_100deed0 = (uint)ROUND((float)(*puVar7 & 0xff) * fVar2 - _DAT_1001e530);
          puVar8[3] = ((uVar3 & 0xff | 0xffffff00) << 8 | uVar4 & 0xff) << 8 | DAT_100deed0 & 0xff;
        }
        else {
          puVar8[4] = iVar5 << 0x18;
        }
        puVar8 = puVar8 + 8;
        puVar7 = puVar7 + 8;
        local_c = local_c + -1;
      } while (local_c != 0);
    }
    DAT_100de174 = DAT_100de174 + -1 + param_2;
    iVar5 = (**(code **)(*DAT_100bed48 + 0x70))
                      (DAT_100bed48,3,0x1c4,&DAT_100de198,param_2,-(DAT_100de15c != 0) & 4U | 0x18);
    if (iVar5 != 0) {
      puVar1 = (undefined4 *)(DAT_100de130 + 0xc);
      pcVar6 = thunk_FUN_10003470(iVar5);
      (*(code *)*puVar1)(s_d3d_DrawLineStrip_error___s_1001e50c,pcVar6);
    }
  }
  return;
}

