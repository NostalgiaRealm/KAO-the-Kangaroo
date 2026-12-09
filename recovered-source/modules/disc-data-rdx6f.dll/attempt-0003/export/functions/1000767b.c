/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000767b FUN_1000767b
 * Signature and identifiers may be inferred. Body: 1000767b-100076d4
 * Decompiler message: 
 */

void __cdecl FUN_1000767b(char *param_1)

{
  char cVar1;
  char cVar2;
  undefined *this;
  uint uVar3;
  undefined *puVar4;
  
  this = (undefined *)(int)*param_1;
  uVar3 = FUN_1000af27((uint)this);
  if (uVar3 != 0x65) {
    do {
      param_1 = param_1 + 1;
      if (DAT_10020a98 < 2) {
        uVar3 = (byte)PTR_DAT_10020aa4[*param_1 * 2] & 4;
        this = PTR_DAT_10020aa4;
      }
      else {
        puVar4 = (undefined *)0x4;
        uVar3 = FUN_1000aeaa(this,(int)*param_1,4);
        this = puVar4;
      }
    } while (uVar3 != 0);
  }
  cVar2 = *param_1;
  *param_1 = DAT_10020a9c;
  do {
    param_1 = param_1 + 1;
    cVar1 = *param_1;
    *param_1 = cVar2;
    cVar2 = cVar1;
  } while (*param_1 != '\0');
  return;
}

