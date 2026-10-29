/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004bde71 FUN_004bde71
 * Signature and identifiers may be inferred. Body: 004bde71-004bdf38
 * Decompiler message: 
 */

uint FUN_004bde71(ushort *param_1,byte *param_2,uint param_3)

{
  byte bVar1;
  int iVar2;
  
  if ((param_2 != (byte *)0x0) && (param_3 != 0)) {
    bVar1 = *param_2;
    if (bVar1 != 0) {
      if (DAT_00647c9c == 0) {
        if (param_1 != (ushort *)0x0) {
          *param_1 = (ushort)bVar1;
        }
        return 1;
      }
      if ((PTR_DAT_004e08f0[(uint)bVar1 * 2 + 1] & 0x80) == 0) {
        iVar2 = CallDLL(DAT_00647cac,9,param_2,1,param_1,param_1 != (ushort *)0x0);
        if (iVar2 != 0) {
          return 1;
        }
      }
      else {
        if (1 < (int)DAT_004e0afc) {
          if ((int)param_3 < (int)DAT_004e0afc) {
            DAT_00647bbc = 0x2a;
            return 0xffffffff;
          }
          iVar2 = CallDLL(DAT_00647cac,9,param_2,DAT_004e0afc,param_1,param_1 != (ushort *)0x0);
          if (iVar2 != 0) {
            return DAT_004e0afc;
          }
        }
        if ((DAT_004e0afc <= param_3) && (param_2[1] != 0)) {
          return DAT_004e0afc;
        }
      }
      DAT_00647bbc = 0x2a;
      return 0xffffffff;
    }
    if (param_1 != (ushort *)0x0) {
      *param_1 = 0;
    }
  }
  return 0;
}

