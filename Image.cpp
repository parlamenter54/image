#include<iostream>
#include<algorithm>
#include<cmath>
enum class MirrorType{Vertical,Horizontal};
class Image{
	struct Data{
		unsigned char* p;
		int r,c,ch,ref;
		Data(int rr,int cc,int chh):r(rr),c(cc),ch(chh),ref(1){p=new unsigned char[r*c*ch];}
		Data(int rr,int cc,int chh,unsigned char* d):r(rr),c(cc),ch(chh),ref(1){
			p=new unsigned char[r*c*ch];
			for(int i=0;i<r*c*ch;i++)p[i]=d[i];}
		~Data(){delete[]p;}};
	Data* d;
	void copyOnWrite(){if(d&&d->ref>1){Data* n=new Data(d->r,d->c,d->ch,d->p);d->ref--;d=n;}}
public:
	Image():d(nullptr){}
	Image(int r,int c,int ch){if(r>0&&c>0&&ch>0)d=new Data(r,c,ch);else d=nullptr;}
	Image(int r,int c,int ch,unsigned char* p){if(r>0&&c>0&&ch>0&&p)d=new Data(r,c,ch,p);else d=nullptr;}
	Image(const Image& i):d(i.d){if(d)d->ref++;}
	virtual ~Image(){release();}
	Image& operator=(const Image& i){
		if(this!=&i){release();d=i.d;if(d)d->ref++;}
		return*this;}
	Image clone(){return d?Image(d->r,d->c,d->ch,d->p):Image();}
	void copyTo(Image& i){i.release();if(d)i.d=new Data(d->r,d->c,d->ch,d->p);}
	void create(int r,int c,int ch){if(r>0&&c>0&&ch>0){release();d=new Data(r,c,ch);}}
	bool empty(){return!d;}
	void release(){if(d){d->ref--;if(!d->ref)delete d;d=nullptr;}}
	Image col(int x){
		if(!d||x<0||x>=d->c)return Image();
		Image res(d->r,1,d->ch);
		for(int i=0;i<d->r;i++)for(int ch=0;ch<d->ch;ch++)
			res.d->p[i*res.d->ch+ch]=d->p[i*d->c*d->ch+x*d->ch+ch];
		return res;}
	Image row(int y){
		if(!d||y<0||y>=d->r)return Image();
		Image res(1,d->c,d->ch);
		for(int i=0;i<d->c;i++)for(int ch=0;ch<d->ch;ch++)
			res.d->p[i*res.d->ch+ch]=d->p[y*d->c*d->ch+i*d->ch+ch];
		return res;}
	const unsigned char* data()const{return d?d->p:nullptr;}
	unsigned char* data(){copyOnWrite();return d?d->p:nullptr;}
	int rows(){return d?d->r:0;}
	int cols(){return d?d->c:0;}
	int total(){return d?d->r*d->c*d->ch:0;}
	int channels(){return d?d->ch:0;}
	unsigned char& at(int i){
		if(!d||i<0||i>=d->r*d->c*d->ch)throw std::out_of_range("out");
		copyOnWrite();return d->p[i];}
	const unsigned char& at(int i)const{
		if(!d||i<0||i>=d->r*d->c*d->ch)throw std::out_of_range("out");
		return d->p[i];}
	static Image zeros(int r,int c,int ch){
		Image res(r,c,ch);
		if(res.d)for(int i=0;i<r*c*ch;i++)res.d->p[i]=0;
		return res;}
	static Image values(int r,int c,int ch,unsigned char v){
		Image res(r,c,ch);
		if(res.d)for(int i=0;i<r*c*ch;i++)res.d->p[i]=v;
		return res;}
	void Mirror(MirrorType t){
		if(!d)return;
		copyOnWrite();
		if(t==MirrorType::Horizontal)
			for(int i=0;i<d->r;i++)for(int j=0;j<d->c/2;j++)for(int ch=0;ch<d->ch;ch++)
				std::swap(d->p[i*d->c*d->ch+j*d->ch+ch],d->p[i*d->c*d->ch+(d->c-1-j)*d->ch+ch]);
		else
			for(int i=0;i<d->r/2;i++)for(int j=0;j<d->c;j++)for(int ch=0;ch<d->ch;ch++)
				std::swap(d->p[i*d->c*d->ch+j*d->ch+ch],d->p[(d->r-1-i)*d->c*d->ch+j*d->ch+ch]);}
	void Rotate(double a){
		if(!d)return;
		int ang=((int)a)%360;if(ang<0)ang+=360;
		if(ang%90)return;
		copyOnWrite();
		if(ang==90||ang==270){
			int nr=d->c,nc=d->r;
			unsigned char* nd=new unsigned char[nr*nc*d->ch];
			for(int i=0;i<d->r;i++)for(int j=0;j<d->c;j++)for(int ch=0;ch<d->ch;ch++)
				if(ang==90)nd[j*nc*d->ch+(nc-1-i)*d->ch+ch]=d->p[i*d->c*d->ch+j*d->ch+ch];
				else nd[(nr-1-j)*nc*d->ch+i*d->ch+ch]=d->p[i*d->c*d->ch+j*d->ch+ch];
			delete[]d->p;d->p=nd;d->r=nr;d->c=nc;}
		else if(ang==180)
			for(int i=0;i<d->r/2;i++)for(int j=0;j<d->c;j++)for(int ch=0;ch<d->ch;ch++)
				std::swap(d->p[i*d->c*d->ch+j*d->ch+ch],d->p[(d->r-1-i)*d->c*d->ch+(d->c-1-j)*d->ch+ch]);}
	size_t countRef(){return d?d->ref:0;}};