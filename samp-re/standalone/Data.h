// Initial contents of the image area: the data tables of samp.dll 0.3.7-R3-1.
#pragma once

// Fills the data part of the area. samp::g_base has to be set and the area has to be writable. Everything not listed in data/ is zero.
void FillImageData();
