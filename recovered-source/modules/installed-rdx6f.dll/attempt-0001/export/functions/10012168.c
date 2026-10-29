/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10012168 FUN_10012168
 * Signature and identifiers may be inferred. Body: 10012168-10012313
 * Decompiler message: 
 */

bool __cdecl FUN_10012168(int *param_1)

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
      if (DAT_100dedf0 == 0) {
        FUN_10012314(1,1,uVar5,4,1,0,0,2,0,0,0);
        FUN_10012314(0,1,param_1[5],10,5,0,0,2,0,0,0);
      }
      else {
        if (DAT_100dee90 != 0) {
          uVar6 = (uint)DAT_100dee96;
          uVar3 = 0;
          uVar4 = 0;
        }
        else {
          uVar3 = (uint)DAT_100dee94;
          uVar6 = 0;
          uVar4 = (uint)DAT_100dee96;
        }
        FUN_10012314(1,(uint)(DAT_100dee90 == 0),uVar5,(uint)DAT_100dee92,uVar4,uVar3,uVar6,
                     (uint)DAT_100dee98,(uint)DAT_100dee9a,(uint)DAT_100dee9c,(uint)DAT_100dee9e);
        if (DAT_100dee3c != 0) {
          uVar6 = (uint)DAT_100dee42;
          uVar3 = 0;
          uVar4 = 0;
          uVar5 = param_1[5];
        }
        else {
          uVar3 = (uint)DAT_100dee40;
          uVar6 = 0;
          uVar4 = (uint)DAT_100dee42;
          uVar5 = param_1[5];
        }
        FUN_10012314(0,(uint)(DAT_100dee3c == 0),uVar5,(uint)DAT_100dee3e,uVar4,uVar3,uVar6,
                     (uint)DAT_100dee44,(uint)DAT_100dee46,(uint)DAT_100dee48,(uint)DAT_100dee4a);
      }
    }
    iVar1 = param_1[7];
    if (DAT_10021f64 < DAT_10021f74) {
      if ((DAT_10021f64 <= iVar1) && (iVar1 <= DAT_10021f74)) {
        if ((DAT_10021f64 < iVar1) && (iVar1 < DAT_10021f74)) {
          return true;
        }
LAB_100122e0:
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
      if ((iVar1 <= DAT_10021f74) || (DAT_10021f64 <= iVar1)) goto LAB_100122e0;
    }
  }
  return false;
}

