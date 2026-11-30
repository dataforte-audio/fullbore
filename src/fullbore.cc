// generated from file 'src/fullbore.dsp' by dsp2cc:
// Code generated with Faust 2.85.9 (https://faust.grame.fr)


namespace fullbore {

class Dsp: public PluginLV2 {
private:
	uint32_t fSampleRate;
	double fConst0;
	double fConst1;
	double fConst2;
	double fConst3;
	double fConst4;
	double fConst5;
	double fConst6;
	double fConst7;
	double fConst8;
	double fConst9;
	double fConst10;
	double fConst11;
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT	*fHslider0_;
	double fRec1[2];
	double fConst12;
	double fConst13;
	double fConst14;
	FAUSTFLOAT fEntry0;
	FAUSTFLOAT	*fEntry0_;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT	*fHslider1_;
	double fRec3[2];
	FAUSTFLOAT fEntry1;
	FAUSTFLOAT	*fEntry1_;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT	*fHslider2_;
	double fRec4[2];
	FAUSTFLOAT fEntry2;
	FAUSTFLOAT	*fEntry2_;
	double fConst15;
	double fConst16;
	double fConst17;
	double fConst18;
	double fConst19;
	double fConst20;
	double fConst21;
	double fVec0[2];
	double fConst22;
	double fConst23;
	double fConst24;
	double fRec7[2];
	double fConst25;
	double fConst26;
	double fConst27;
	double fRec6[2];
	double fRec5[3];
	double fConst28;
	double fConst29;
	double fConst30;
	double fConst31;
	double fConst32;
	double fConst33;
	double fConst34;
	double fConst35;
	double fConst36;
	double fConst37;
	double fConst38;
	double fConst39;
	double fConst40;
	double fConst41;
	double fConst42;
	double fConst43;
	double fConst44;
	double fConst45;
	double fConst46;
	double fConst47;
	double fConst48;
	double fConst49;
	double fConst50;
	double fConst51;
	double fConst52;
	double fConst53;
	double fConst54;
	double fConst55;
	double fConst56;
	double fConst57;
	double fConst58;
	double fConst59;
	double fConst60;
	double fConst61;
	double fConst62;
	double fConst63;
	double fConst64;
	double fConst65;
	double fConst66;
	double fConst67;
	double fConst68;
	double fConst69;
	double fConst70;
	double fConst71;
	double fRec8[4];
	double fConst72;
	double fConst73;
	double fConst74;
	double fConst75;
	double fConst76;
	double fConst77;
	FAUSTFLOAT fEntry3;
	FAUSTFLOAT	*fEntry3_;
	double fRec2[3];
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT	*fHslider3_;
	double fRec9[2];
	double fVec1[2];
	double fConst78;
	double fConst79;
	double fRec0[2];

	void connect(uint32_t port,void* data);
	void clear_state_f();
	void init(uint32_t sample_rate);
	void compute(int count, FAUSTFLOAT *input0, FAUSTFLOAT *output0);

	static void clear_state_f_static(PluginLV2*);
	static void init_static(uint32_t sample_rate, PluginLV2*);
	static void compute_static(int count, FAUSTFLOAT *input0, FAUSTFLOAT *output0, PluginLV2*);
	static void del_instance(PluginLV2 *p);
	static void connect_static(uint32_t port,void* data, PluginLV2 *p);
public:
	Dsp();
	~Dsp();
};



Dsp::Dsp()
	: PluginLV2() {
	version = PLUGINLV2_VERSION;
	id = "fullbore";
	name = N_("Fullbore");
	mono_audio = compute_static;
	stereo_audio = 0;
	set_samplerate = init_static;
	activate_plugin = 0;
	connect_ports = connect_static;
	clear_state = clear_state_f_static;
	delete_instance = del_instance;
}

Dsp::~Dsp() {
}

inline void Dsp::clear_state_f()
{
	for (int l0 = 0; l0 < 2; l0 = l0 + 1) fRec1[l0] = 0.0;
	for (int l1 = 0; l1 < 2; l1 = l1 + 1) fRec3[l1] = 0.0;
	for (int l2 = 0; l2 < 2; l2 = l2 + 1) fRec4[l2] = 0.0;
	for (int l3 = 0; l3 < 2; l3 = l3 + 1) fVec0[l3] = 0.0;
	for (int l4 = 0; l4 < 2; l4 = l4 + 1) fRec7[l4] = 0.0;
	for (int l5 = 0; l5 < 2; l5 = l5 + 1) fRec6[l5] = 0.0;
	for (int l6 = 0; l6 < 3; l6 = l6 + 1) fRec5[l6] = 0.0;
	for (int l7 = 0; l7 < 4; l7 = l7 + 1) fRec8[l7] = 0.0;
	for (int l8 = 0; l8 < 3; l8 = l8 + 1) fRec2[l8] = 0.0;
	for (int l9 = 0; l9 < 2; l9 = l9 + 1) fRec9[l9] = 0.0;
	for (int l10 = 0; l10 < 2; l10 = l10 + 1) fVec1[l10] = 0.0;
	for (int l11 = 0; l11 < 2; l11 = l11 + 1) fRec0[l11] = 0.0;
}

void Dsp::clear_state_f_static(PluginLV2 *p)
{
	static_cast<Dsp*>(p)->clear_state_f();
}

inline void Dsp::init(uint32_t sample_rate)
{
	fSampleRate = sample_rate;
	fConst0 = std::min<double>(1.92e+05, std::max<double>(1.0, static_cast<double>(fSampleRate)));
	fConst1 = std::tan(9.345794392523366 / fConst0);
	fConst2 = 1.0 / fConst1;
	fConst3 = 1.0 - fConst2;
	fConst4 = 6.168908361e+13 * fConst0;
	fConst5 = 2.0 * fConst0;
	fConst6 = mydsp_faustpower2_f(fConst5);
	fConst7 = 668578361.0 * fConst6;
	fConst8 = fConst7 + fConst4;
	fConst9 = 7.2875e+14 * fConst0;
	fConst10 = 7.5625e+10 * fConst6;
	fConst11 = fConst10 + fConst9;
	fConst12 = 7.5625e+14 * fConst0;
	fConst13 = 0.1 * (fConst10 + fConst12);
	fConst14 = 0.1 * (fConst10 - fConst12);
	fConst15 = 2.397e-07 * fConst6;
	fConst16 = 1.02e-10 * fConst0;
	fConst17 = 9.4e+03 * fConst0;
	fConst18 = 0.0052734 * fConst6;
	fConst19 = fConst18 + fConst17;
	fConst20 = 2.244e-06 * fConst0;
	fConst21 = fConst18 - fConst17;
	fConst22 = 1.0 / std::tan(31.94684045747876 / fConst0);
	fConst23 = 1.0 - fConst22;
	fConst24 = 1.0 / (fConst22 + 1.0);
	fConst25 = 1.0 / std::tan(5e+01 / fConst0);
	fConst26 = 1.0 - fConst25;
	fConst27 = 1.0 / (fConst25 + 1.0);
	fConst28 = mydsp_faustpower3_f(fConst5);
	fConst29 = 0.035955 * fConst28;
	fConst30 = 23.97 * fConst6;
	fConst31 = fConst30 + fConst29;
	fConst32 = 0.0102 * fConst0;
	fConst33 = 7.65e-06 * fConst6;
	fConst34 = fConst33 + fConst32;
	fConst35 = 2.397e-07 * fConst28;
	fConst36 = 5.1e-11 * fConst6;
	fConst37 = 0.0412284 * fConst28;
	fConst38 = 4723.97 * fConst6;
	fConst39 = fConst38 + fConst37;
	fConst40 = 2.0102 * fConst0;
	fConst41 = 8.772e-06 * fConst6;
	fConst42 = fConst41 + fConst40;
	fConst43 = 9.4e+11 * fConst0;
	fConst44 = 7.0552734e+08 * fConst6;
	fConst45 = fConst44 + fConst43;
	fConst46 = 791.01 * fConst28;
	fConst47 = fConst46 + fConst45;
	fConst48 = 300224.4 * fConst0;
	fConst49 = 0.1683 * fConst6;
	fConst50 = fConst49 + fConst48;
	fConst51 = 2e+08 * fConst0;
	fConst52 = 1.72e+05 * fConst6;
	fConst53 = fConst52 - fConst51;
	fConst54 = 1.5e+05 * fConst6;
	fConst55 = fConst54 - fConst51;
	fConst56 = 4.4e+12 * fConst0;
	fConst57 = 3.3e+09 * fConst6;
	fConst58 = fConst57 - fConst56;
	fConst59 = fConst30 - fConst29;
	fConst60 = fConst38 - fConst37;
	fConst61 = fConst44 - (fConst46 + fConst43);
	fConst62 = 0.107865 * fConst28;
	fConst63 = fConst62 - fConst30;
	fConst64 = 7.191e-07 * fConst28;
	fConst65 = 0.1236852 * fConst28;
	fConst66 = fConst65 - fConst38;
	fConst67 = 2373.0299999999997 * fConst28;
	fConst68 = fConst67 - fConst45;
	fConst69 = fConst30 + fConst62;
	fConst70 = fConst38 + fConst65;
	fConst71 = fConst43 - (fConst44 + fConst67);
	fConst72 = fConst52 + fConst51;
	fConst73 = fConst54 + fConst51;
	fConst74 = fConst57 + fConst56;
	fConst75 = fConst51 - fConst52;
	fConst76 = fConst51 - fConst54;
	fConst77 = fConst56 - fConst57;
	fConst78 = 0.1 / fConst1;
	fConst79 = 1.0 / (fConst2 + 1.0);
	clear_state_f();
}

void Dsp::init_static(uint32_t sample_rate, PluginLV2 *p)
{
	static_cast<Dsp*>(p)->init(sample_rate);
}

void always_inline Dsp::compute(int count, FAUSTFLOAT *input0, FAUSTFLOAT *output0)
{
#define fHslider0 (*fHslider0_)
#define fEntry0 (*fEntry0_)
#define fHslider1 (*fHslider1_)
#define fEntry1 (*fEntry1_)
#define fHslider2 (*fHslider2_)
#define fEntry2 (*fEntry2_)
#define fEntry3 (*fEntry3_)
#define fHslider3 (*fHslider3_)
	double fSlow0 = 0.0010000000000000009 * static_cast<double>(fHslider0);
	double fSlow1 = static_cast<double>(fEntry0);
	int iSlow2 = fSlow1 > 0.5;
	double fSlow3 = 0.0010000000000000009 * static_cast<double>(fHslider1);
	double fSlow4 = static_cast<double>(fEntry1);
	double fSlow5 = 0.0010000000000000009 * static_cast<double>(fHslider2);
	double fSlow6 = static_cast<double>(fEntry2);
	double fSlow7 = ((static_cast<int>(fSlow6)) ? 6.8e-08 : 4.7e-08);
	double fSlow8 = fConst15 * fSlow7;
	double fSlow9 = fConst16 + fSlow8;
	double fSlow10 = fConst19 * fSlow7;
	double fSlow11 = 2.0 * fSlow4;
	double fSlow12 = fSlow8 - fConst16;
	double fSlow13 = fConst21 * fSlow7;
	double fSlow14 = 4.794e-07 * fSlow4;
	int iSlow15 = fSlow1 == 2.0;
	double fSlow16 = fConst34 + fConst31 * fSlow7;
	double fSlow17 = fConst35 * fSlow7;
	double fSlow18 = fConst36 + fSlow17;
	double fSlow19 = fConst39 * fSlow7;
	double fSlow20 = fConst47 * fSlow7;
	double fSlow21 = fConst6 * fSlow4;
	double fSlow22 = fConst55 * fSlow4;
	double fSlow23 = fConst33 + (fConst59 * fSlow7 - fConst32);
	double fSlow24 = fConst36 - fSlow17;
	double fSlow25 = fConst60 * fSlow7;
	double fSlow26 = fConst61 * fSlow7;
	double fSlow27 = fConst63 * fSlow7 - fConst34;
	double fSlow28 = fConst64 * fSlow7;
	double fSlow29 = fSlow28 - fConst36;
	double fSlow30 = fConst66 * fSlow7;
	double fSlow31 = fConst68 * fSlow7;
	double fSlow32 = fConst32 - (fConst33 + fConst69 * fSlow7);
	double fSlow33 = fConst36 + fSlow28;
	double fSlow34 = fConst70 * fSlow7;
	double fSlow35 = fConst71 * fSlow7;
	double fSlow36 = fConst73 * fSlow4;
	double fSlow37 = fConst76 * fSlow4;
	int iSlow38 = static_cast<double>(fEntry3) > 0.5;
	int iSlow39 = fSlow6 > 0.5;
	double fSlow40 = ((iSlow38) ? ((iSlow39) ? 4.66e-09 : 2.26e-08) : ((iSlow39) ? 7.02e-09 : 2.44e-08));
	double fSlow41 = ((iSlow38) ? ((iSlow39) ? 0.09306 : 0.085305) : ((iSlow39) ? 0.04653 : 0.085305));
	double fSlow42 = ((iSlow38) ? ((iSlow39) ? 7.02e-09 : 1.6e-06) : ((iSlow39) ? 2.52e-09 : 7.02e-09));
	double fSlow43 = ((iSlow38) ? ((iSlow39) ? 0.04653 : 0.038775000000000004) : ((iSlow39) ? 0.0452892 : 0.04653));
	double fSlow44 = 0.0010000000000000009 * static_cast<double>(fHslider3);
	for (int i0 = 0; i0 < count; i0 = i0 + 1) {
		fRec1[0] = fSlow0 + 0.999 * fRec1[1];
		double fTemp0 = 0.1 * fRec1[0] * (fConst13 * fRec1[0] - fConst11) + -6.87555e+16 - fConst8;
		double fTemp1 = 6.875e+13 * fRec1[0];
		fRec3[0] = fSlow3 + 0.999 * fRec3[1];
		double fTemp2 = 1e+05 * fRec3[0] + 2.2e+04;
		fRec4[0] = fSlow5 + 0.999 * fRec4[1];
		double fTemp3 = 5e+04 * fRec4[0] + fSlow4 * fTemp2;
		double fTemp4 = fConst20 + fSlow10 + fSlow9 * fTemp3 + 1.0;
		double fTemp5 = 1e+05 * fRec4[0] + fSlow11 * fTemp2;
		double fTemp6 = -4.4e+04 - fTemp5;
		double fTemp7 = fSlow13 + fTemp3 * fSlow12 + 1.0 - fConst20;
		double fTemp8 = fConst6 * fSlow7 * (-0.0105468 - (0.02397 * fRec4[0] + fSlow14 * fTemp2)) + 2.0;
		double fTemp9 = static_cast<double>(input0[i0]);
		fVec0[0] = fTemp9;
		fRec7[0] = -(fConst24 * (fConst23 * fRec7[1] - fConst22 * (fTemp9 - fVec0[1])));
		fRec6[0] = -(fConst27 * (fConst26 * fRec6[1] - fConst25 * (fRec7[0] - fRec7[1])));
		fRec5[0] = fRec6[0] - (fRec5[1] * fTemp8 + fRec5[2] * fTemp7) / fTemp4;
		double fTemp10 = fTemp5 + 4.4e+04;
		double fTemp11 = fSlow7 * (fRec5[0] * fTemp10 + fRec5[2] * fTemp6);
		double fTemp12 = ((iSlow15) ? fConst50 + fSlow20 + 5e+04 * fRec4[0] * (fConst42 + fSlow19 + fSlow4 * fTemp2 * fSlow18) + fSlow4 * fTemp2 * fSlow16 + 1e+08 : fTemp4);
		double fTemp13 = fSlow21 * fTemp2;
		fRec8[0] = fRec6[0] - (fRec8[1] * ((iSlow15) ? fConst48 + (fSlow35 + 5e+04 * fRec4[0] * (fConst40 - (fConst41 + fSlow34 + fSlow4 * fTemp2 * fSlow33)) + fSlow4 * fTemp2 * fSlow32 + 3e+08 - fConst49) : fTemp8) + fRec8[2] * ((iSlow15) ? fSlow31 + 5e+04 * fRec4[0] * (fSlow30 + fSlow4 * fSlow29 * fTemp2 - fConst42) + fSlow4 * fTemp2 * fSlow27 + 3e+08 - fConst50 : fTemp7) + fRec8[3] * ((iSlow15) ? fConst49 + (fSlow26 + 5e+04 * fRec4[0] * (fConst41 + (fSlow25 + fSlow4 * fTemp2 * fSlow24 - fConst40)) + fSlow4 * fTemp2 * fSlow23 + 1e+08 - fConst48) : 0.0)) / fTemp12;
		double fTemp14 = fSlow7 * (fConst74 + fSlow36 * fTemp2 + 5e+04 * fRec4[0] * (fConst72 + fTemp13));
		double fTemp15 = (fRec8[0] * ((iSlow15) ? fTemp14 : fConst0 * fSlow7 * fTemp10) + fRec8[1] * ((iSlow15) ? fSlow7 * (fConst77 + fSlow37 * fTemp2 - 5e+04 * fRec4[0] * (fTemp13 - fConst75)) : 0.0) + fRec8[2] * ((iSlow15) ? -fTemp14 : fConst0 * fSlow7 * fTemp6) + fRec8[3] * ((iSlow15) ? fSlow7 * (fConst58 + fSlow22 * fTemp2 + 5e+04 * fRec4[0] * (fConst53 + fTemp13)) : 0.0)) / fTemp12;
		double fTemp16 = std::max<double>(-fTemp15, 0.0);
		double fTemp17 = fTemp3 + 2.2e+04;
		double fTemp18 = fSlow40 * fTemp17;
		double fTemp19 = fSlow42 * fTemp17;
		double fTemp20 = std::max<double>(fTemp15, 0.0);
		double fTemp21 = std::max<double>(fTemp20, 0.0);
		double fTemp22 = fSlow43 * std::log(fTemp21 / fTemp19 + 1.0);
		double fTemp23 = std::max<double>(fTemp20 + (-2.1 - (fTemp22 + std::sqrt(28.57142857142857 * (fTemp21 / fTemp17)))), 0.0);
		double fTemp24 = std::max<double>(fTemp20 + (-2.1 - (std::sqrt(28.57142857142857 * (fTemp23 / fTemp17)) + fSlow43 * std::log(fTemp23 / fTemp19 + 1.0))), 0.0);
		double fTemp25 = fRec6[0] + ((fTemp15 >= 0.0) ? fTemp20 - fTemp17 * ((iSlow38) ? std::max<double>(fTemp20 + (-2.1 - (std::sqrt(28.57142857142857 * (fTemp24 / fTemp17)) + fSlow43 * std::log(fTemp24 / fTemp19 + 1.0))), 0.0) / fTemp17 : std::max<double>(fTemp20 - fSlow43 * std::log(std::max<double>(fTemp20 - fSlow43 * std::log(std::max<double>(fTemp20 - fTemp22, 0.0) / fTemp19 + 1.0), 0.0) / fTemp19 + 1.0), 0.0) / fTemp17) : std::max<double>(fTemp16 - fSlow41 * std::log(std::max<double>(fTemp16 - fSlow41 * std::log(std::max<double>(fTemp16 - fSlow41 * std::log(std::max<double>(fTemp16, 0.0) / fTemp18 + 1.0), 0.0) / fTemp18 + 1.0), 0.0) / fTemp18 + 1.0), 0.0) - fTemp16);
		fRec2[0] = ((iSlow2) ? fTemp25 / std::sqrt(std::sqrt(mydsp_faustpower4_f(0.2777777777777778 * std::fabs(fTemp25)) + 1.0)) : fConst0 * (fTemp11 / (fTemp4 * std::sqrt(std::sqrt(mydsp_faustpower4_f(0.2777777777777778 * std::fabs(fConst0 * (fTemp11 / fTemp4))) + 1.0))))) - (fRec2[1] * (fConst6 * (0.1 * fRec1[0] * (1.5125e+11 - 1.5125e+10 * fRec1[0]) + 1337156722.0) + -1.37511e+17) + fRec2[2] * (fConst4 + (0.1 * fRec1[0] * (fConst9 + (fConst14 * fRec1[0] - fConst10)) + -6.87555e+16 - fConst7))) / fTemp0;
		double fTemp26 = fRec2[0] * (fConst0 * (0.1 * fRec1[0] * (fTemp1 + -7.15e+14) + -6.0790851e+12) + -6.2505e+16) - 1.2501e+17 * fRec2[1] + fRec2[2] * (fConst0 * (0.1 * fRec1[0] * (7.15e+14 - fTemp1) + 6.0790851e+12) + -6.2505e+16);
		fRec9[0] = fSlow44 + 0.999 * fRec9[1];
		double fTemp27 = fRec9[0] * fTemp26 / (fTemp0 * std::sqrt(std::sqrt(mydsp_faustpower4_f(0.2777777777777778 * std::fabs(fTemp26 / fTemp0)) + 1.0)));
		fVec1[0] = fTemp27;
		fRec0[0] = fConst79 * (fConst78 * (fTemp27 - fVec1[1]) - fConst3 * fRec0[1]);
		output0[i0] = static_cast<FAUSTFLOAT>(fRec0[0]);
		fRec1[1] = fRec1[0];
		fRec3[1] = fRec3[0];
		fRec4[1] = fRec4[0];
		fVec0[1] = fVec0[0];
		fRec7[1] = fRec7[0];
		fRec6[1] = fRec6[0];
		fRec5[2] = fRec5[1];
		fRec5[1] = fRec5[0];
		for (int j0 = 3; j0 > 0; j0 = j0 - 1) {
			fRec8[j0] = fRec8[j0 - 1];
		}
		fRec2[2] = fRec2[1];
		fRec2[1] = fRec2[0];
		fRec9[1] = fRec9[0];
		fVec1[1] = fVec1[0];
		fRec0[1] = fRec0[0];
	}
#undef fHslider0
#undef fEntry0
#undef fHslider1
#undef fEntry1
#undef fHslider2
#undef fEntry2
#undef fEntry3
#undef fHslider3
}

void __rt_func Dsp::compute_static(int count, FAUSTFLOAT *input0, FAUSTFLOAT *output0, PluginLV2 *p)
{
	static_cast<Dsp*>(p)->compute(count, input0, output0);
}


void Dsp::connect(uint32_t port,void* data)
{
	switch ((PortIndex)port)
	{
	case BOOST: 
		fHslider1_ = (float*)data; // , 0.0, 0.0, 1e+01, 0.01 
		break;
	case DRIVE: 
		fHslider2_ = (float*)data; // , 4.0, 0.0, 1e+01, 0.01 
		break;
	case TONE: 
		fHslider0_ = (float*)data; // , 5.0, 0.0, 1e+01, 0.01 
		break;
	case VOLUME: 
		fHslider3_ = (float*)data; // , 5.0, 0.0, 1e+01, 0.01 
		break;
	case BOOSTON: 
		fEntry1_ = (float*)data; // , 0.0, 0.0, 1.0, 1.0 
		break;
	case CLIP: 
		fEntry3_ = (float*)data; // , 1.0, 0.0, 1.0, 1.0 
		break;
	case ERA: 
		fEntry2_ = (float*)data; // , 1.0, 0.0, 1.0, 1.0 
		break;
	case MODE: 
		fEntry0_ = (float*)data; // , 1.0, 0.0, 2.0, 1.0 
		break;
	default:
		break;
	}
}

void Dsp::connect_static(uint32_t port,void* data, PluginLV2 *p)
{
	static_cast<Dsp*>(p)->connect(port, data);
}


PluginLV2 *plugin() {
	return new Dsp();
}

void Dsp::del_instance(PluginLV2 *p)
{
	delete static_cast<Dsp*>(p);
}

/*
typedef enum
{
   BOOST, 
   BOOSTON, 
   CLIP, 
   DRIVE, 
   ERA, 
   MODE, 
   TONE, 
   VOLUME, 
} PortIndex;
*/

} // end namespace fullbore
