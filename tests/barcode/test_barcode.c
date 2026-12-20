#include <assert.h>
#include <stdio.h>
#include "hal/ui/hal_raster.h"

static uint8_t pixels[12800];
static hps_bitmap_t image = {pixels,sizeof(pixels),0u,0u,0u};

static void save(const char *path)
{
    FILE *f = fopen(path,"wb");
    assert(f != NULL);
    assert(fprintf(f,"P4\n%lu %lu\n",(unsigned long)image.width,
                   (unsigned long)image.height)>0);
    assert(fwrite(image.data,image.stride,image.height,f)==image.height);
    assert(fclose(f)==0);
}

int main(void)
{
    static const uint8_t sample[] = "123456";
    static const uint8_t limit[107] = {0u};
    assert(hps_barcode_make(HPS_QR_L,sample,6u,4u,&image)==HPS_OK);
    assert(image.width==116u && image.height==116u);
    save("qr.pbm");
    assert(hps_barcode_make(HPS_CODE128_B,sample,6u,2u,&image)==HPS_OK);
    assert(image.width==242u);
    save("linear.pbm");
    assert(hps_barcode_make(HPS_CODE128_B,limit,1u,1u,&image)!=HPS_OK);
    assert(hps_barcode_make(HPS_QR_L,limit,106u,1u,&image)==HPS_OK);
    assert(hps_barcode_make(HPS_QR_L,limit,107u,1u,&image)!=HPS_OK);
    image.capacity=1u;
    assert(hps_barcode_make(HPS_QR_L,sample,6u,1u,&image)!=HPS_OK);
    assert(image.width==0u);
    image.capacity=sizeof(pixels);
    assert(hal_raster_begin(&image,320u,120u));
    assert(hal_raster_text(&image,0,40,"پشتیبانی",'C',0));
    assert(hal_raster_text(&image,40,40,"منو و رسید تصویری",'C',1));
    assert(hal_raster_text(&image,80,40,"مبلغ (ریال) 25,952",'C',0));
    save("menu.pbm");
    return 0;
}
