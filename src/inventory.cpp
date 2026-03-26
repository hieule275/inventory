
#include "app/inventory.h"
// // -------------------- InventoryManager Method Definitions --------------------
InventoryManager::InventoryManager()
{
    // TODO
    // Khởi tạo các thành phần rỗng
    attributesMatrix=List2D<InventoryAttribute>();
    productNames= List1D<string>();
    quantities=List1D<int>();
}

InventoryManager::InventoryManager(const List2D<InventoryAttribute> &matrix,const List1D<string> &names,const List1D<int> &quantities)
{
    // TODO
    //Sao chép dữ liệu từ các tham số
    attributesMatrix=matrix;
    productNames=names;
    this->quantities=quantities;
}

InventoryManager::InventoryManager(const InventoryManager &other)
{
    // TODO
    // Sao chép dữ liệu từ đối tượng khác
   attributesMatrix=other.attributesMatrix;
   productNames=other.productNames;
   quantities=other.quantities;
}

int InventoryManager::size() const
{
    // TODO
    return quantities.size();
}

List1D<InventoryAttribute> InventoryManager::getProductAttributes(int index) const
{
    // TODO
  if(index<0||index>size()-1){throw out_of_range("Index is invalid!");}

  return attributesMatrix.getRow(index);
}

string InventoryManager::getProductName(int index) const
{
    // TODO
    if(index<0||index>size()-1){throw out_of_range("Index is invalid!");}

    return productNames.get(index);
}

int InventoryManager::getProductQuantity(int index) const
{
    // TODO
    if(index<0||index>size()-1){throw out_of_range("Index is invalid!");}

    return quantities.get(index);
}

void InventoryManager::updateQuantity(int index, int newQuantity)
{
    if(index<0||index>size()-1){throw out_of_range("Index is invalid!");}
    quantities.set(index,newQuantity);
}

void InventoryManager::addProduct(const List1D<InventoryAttribute> &attributes, const string &name, int quantity)
{
    // TODO
       attributesMatrix.setRow(size(),attributes);
       productNames.add(name);
       quantities.add(quantity);
}

void InventoryManager::removeProduct(int index)
{
    // TODO
    if(index<0||index>size()-1){throw out_of_range("Index is invalid!");}
    attributesMatrix.removingAtindex(index);
    productNames.removingAtindex(index);
    quantities.removingAtindex(index);
}


//! tăng dần của cái gì
List1D<string> InventoryManager::query(int attributeIndex, const double &minValue,const double &maxValue, int minQuantity, bool ascending) const
{
    // TODO
    List1D<double>numresult;
    List1D<string> returnresult;
   for(int i=0;i<size();i++)
   {
    double a=getProductAttributes(i).get(attributeIndex).value;
    int num=getProductQuantity(i);
    string ten=getProductName(i);
     if((a>=minValue&&a<=maxValue)&&num>=minQuantity)
     {
        returnresult.add(ten);
        numresult.add(a);
     }
   }
 if(ascending==true)
 {
    for(int i=0;i<returnresult.size()-1;i++)
    {
        int minimumindex=i;
        for(int j=i+1;j<returnresult.size();j++)
        {
            if(numresult.get(j)<numresult.get(minimumindex))
            {minimumindex=j;}
        }
        if(minimumindex!=i)
        {string a=returnresult.get(i);
         double b=numresult.get(i);
        returnresult.set(i,returnresult.get(minimumindex));
        returnresult.set(minimumindex,a);
        numresult.set(minimumindex,b);}
        numresult.set(i,numresult.get(minimumindex));
    }

 }
else
{
    for(int i=0;i<returnresult.size()-1;i++)
    {
        int minimumindex=i;
        for(int j=i+1;j<returnresult.size();j++)
        {
            if(numresult.get(j)>numresult.get(minimumindex))
            {minimumindex=j;}
        }
        if(minimumindex!=i)
        {string a=returnresult.get(i);
         double b=numresult.get(i);
        returnresult.set(i,returnresult.get(minimumindex));
        returnresult.set(minimumindex,a);
        numresult.set(minimumindex,b);}
        numresult.set(i,numresult.get(minimumindex));
    }
}
return returnresult; // Trả về danh sách tên sản phẩm thỏa mãn điều kiện và đã được sắp xếp
}


void InventoryManager::removeDuplicates()
{
    // TODO
   /*for(int i=0;i<size();i++)
   {
   for(int j=i+1;j<size();j++)
   {

    if(getProductName(i)==getProductName(j)&&attributesMatrix.getRow(i).size()==attributesMatrix.getRow(j).size())
    {
        bool a=true;
        for(int n=0;n<attributesMatrix.getRow(i).size();n++)
        {
            if(attributesMatrix.getRow(i).get(n).value!=attributesMatrix.getRow(j).get(n).value)
            {a=false;break;}
        }
        if(a==true)
        {
            int newquantity=quantities.get(i)+quantities.get(j);
            updateQuantity(i,newquantity);
            removeProduct(j);}}}}*/
 for(int i=0;i<size();i++)
 {
    for(int j=i+1;j<size();j++)
    {
        string name1=getProductName(i);
        string name2=getProductName(j);
        int size1=attributesMatrix.getRow(i).size();
        int size2=attributesMatrix.getRow(j).size();
        
        if(name1==name2&&size1==size2)
        {
            bool equal=true;
            for(int n=0;n<size1;n++)
            {
                if(attributesMatrix.getRow(i).get(n).value!=attributesMatrix.getRow(j).get(n).value)
                {equal=false;break;}
            }
            if(equal==true)
            {
                int newquantity=quantities.get(i)+quantities.get(j);
                updateQuantity(i,newquantity);
                removeProduct(j);}
        }
    }
 }
}
//! Hàm này có gọi removeDuplicates hay không
InventoryManager InventoryManager::merge(const InventoryManager &inv1,const InventoryManager &inv2)
{
InventoryManager merginmanager;
for(int i=0;i<inv1.size();i++)
{
    merginmanager.addProduct(inv1.getProductAttributes(i),inv1.getProductName(i),inv1.getProductQuantity(i));
}
for(int i=0;i<inv2.size();i++)
{
    merginmanager.addProduct(inv2.getProductAttributes(i),inv2.getProductName(i),inv2.getProductQuantity(i));
}  
merginmanager.removeDuplicates();
return merginmanager;
}

void InventoryManager::split(InventoryManager &section1,InventoryManager &section2,double ratio) const
{
    // TODO
    double a=size()*ratio;
    int size1=(int)(a+0.9999);
    section1=InventoryManager();
    section2=InventoryManager();
    for(int i=0;i<size1;i++)
    {
        section1.addProduct(getProductAttributes(i),getProductName(i),getProductQuantity(i));
    }
    for(int i=size1;i<size();i++)
    {
        section2.addProduct(getProductAttributes(i),getProductName(i),getProductQuantity(i));
    }
}

List2D<InventoryAttribute> InventoryManager::getAttributesMatrix() const{return attributesMatrix;}

List1D<string> InventoryManager::getProductNames() const{return productNames;}

List1D<int> InventoryManager::getQuantities() const{return quantities;}

string InventoryManager::toString() const
{
    stringstream str;
    str<<"InventoryManager[\n";
    str<<"  AttributesMatrix: [";
    for(int i=0;i<size();i++)
    {
        str<<getProductAttributes(i);
        if(i<size()-1){str<<", ";}
    }
    str<<"],\n";
    str<<"  ProductNames: [";
    for(int i=0;i<size();i++)
    {
        str<<getProductName(i);
        if(i<size()-1){str<<", ";}
    }
    str<<"],\n";
    str<<"  Quantities: [";
    for(int i=0;i<size();i++)
    {
        str<<getProductQuantity(i);
        if(i<size()-1){str<<", ";}
    }
    str<<"]\n";
    str<<"]";
    return str.str();
}