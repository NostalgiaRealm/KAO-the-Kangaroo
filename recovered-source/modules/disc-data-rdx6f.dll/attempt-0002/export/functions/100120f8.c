/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 100120f8 FUN_100120f8
 * Signature and identifiers may be inferred. Body: 100120f8-100122a3
 * Decompiler message: 
 */

bool __cdecl FUN_100120f8(int *param_1)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  
  if (DAT_10021ed0 != 0) {
    uVar5 = param_1[5];
    if ((uVar5 != DAT_10021f60) || (uVar5 != DAT_10021f70)) {
      if (DAT_100dedf8 == 0) {
        FUN_100122a4(1,1,uVar5,4,1,0,0,2,0,0,0);
        FUN_100122a4(0,1,param_1[5],10,5,0,0,2,0,0,0);
      }
      else {
        if (DAT_100dee98 != 0) {
          uVar6 = (uint)DAT_100dee9e;
          uVar3 = 0;
          uVar4 = 0;
        }
        else {
          uVar3 = (uint)DAT_100dee9c;
          uVar6 = 0;
          uVar4 = (uint)DAT_100dee9e;
        }
        FUN_100122a4(1,(uint)(DAT_100dee98 == 0),uVar5,(uint)DAT_100dee9a,uVar4,uVar3,uVar6,
                     (uint)DAT_100deea0,(uint)DAT_100deea2,(uint)DAT_100deea4,(uint)DAT_100deea6);
        if (DAT_100dee44 != 0) {
          uVar6 = (uint)DAT_100dee4a;
          uVar3 = 0;
          uVar4 = 0;
          uVar5 = param_1[5];
        }
        else {
          uVar3 = (uint)DAT_100dee48;
          uVar6 = 0;
          uVar4 = (uint)DAT_100dee4a;
          uVar5 = param_1[5];
        }
        FUN_100122a4(0,(uint)(DAT_100dee44 == 0),uVar5,(uint)DAT_100dee46,uVar4,uVar3,uVar6,
                     (uint)DAT_100dee4c,(uint)DAT_100dee4e,(uint)DAT_100dee50,(uint)DAT_100dee52);
      }
    }
    iVar1 = param_1[7];
    if (DAT_10021f64 < DAT_10021f74) {
      if ((DAT_10021f64 <= iVar1) && (iVar1 <= DAT_10021f74)) {
        if ((DAT_10021f64 < iVar1) && (iVar1 < DAT_10021f74)) {
          return true;
        }
LAB_10012270:
        iVar2 = ((param_1[2] * 0x3c + param_1[1]) * 0x3c + *param_1) * 1000;
        if (iVar1 == DAT_10021f64) {
          return DAT_10021f68 <= iVar2;
        }
        return iVar2 < DAT_10021f78;
      }
    }
    else {
      if (iVar1 < DAT_10021f74) {
        return true;
      }
      if (DAT_10021f64 < iVar1) {
        return true;
      }
      if ((iVar1 <= DAT_10021f74) || (DAT_10021f64 <= iVar1)) goto LAB_10012270;
    }
  }
  return false;
}

