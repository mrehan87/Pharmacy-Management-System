
// MedStock frontend connected to C++ backend API

// Medicine records will now come from the C++ backend.
let medicines = [];

const API_BASE = "http://localhost:8080/api";

// Supplier records are currently stored in frontend memory.
const suppliers = [
  {id:"SUP-001",name:"HealthPlus Distributors",phone:"0300-1234567",email:"sales@healthplus.pk"},
  {id:"SUP-002",name:"MediCare Supplies",phone:"0312-7654321",email:"info@medicare.pk"},
  {id:"SUP-003",name:"Wellness Pharma",phone:"0321-9876543",email:"contact@wellness.pk"}
];

// API connection functions
async function apiRequest(path, method = "GET", data = null) {
  const options = {
    method,
    headers: {}
  };

  if (data) {
    options.headers["Content-Type"] =
      "application/x-www-form-urlencoded";

    options.body = new URLSearchParams(data).toString();
  }

  const response = await fetch(API_BASE + path, options);
  const result = await response.json();

  if (!response.ok) {
    throw new Error(result.error || "Backend request failed");
  }

  return result;
}

// Load medicine records from C++ backend
async function loadMedicines() {
  try {
    medicines = await apiRequest("/medicines");
    refreshAll();

    console.log("Medicines loaded from C++ backend.");

  } catch (error) {
    console.error("Backend error:", error);
    notify("Backend connection failed. Check the C++ server.");
  }
}

const $ = id => document.getElementById(id);
const money = n => "Rs. " + Number(n).toLocaleString("en-PK");
const statusOf = m => m.qty === 0 ? "Out of Stock" : m.qty <= m.minimum ? "Low Stock" : "In Stock";
const statusClass = s => s === "In Stock" ? "in" : s === "Low Stock" ? "low" : "out";
const dateLabel = d => new Date(d+"T00:00:00").toLocaleDateString("en-GB",{day:"2-digit",month:"short",year:"numeric"});
const daysUntil = d => Math.ceil((new Date(d+"T00:00:00") - new Date(new Date().toDateString()))/86400000);

let toastTimer;

function notify(message){
  const el=$("toast");
  el.textContent=message;
  el.classList.add("show");

  clearTimeout(toastTimer);
  toastTimer=setTimeout(()=>el.classList.remove("show"),2600);
}

function renderMedicineRows(list=medicines,target="medicineRows",withActions=true){
  const body=$(target);

  if(!list.length){
    body.innerHTML=`<tr><td colspan="8" class="empty-state">No medicines found.</td></tr>`;
    return;
  }

  body.innerHTML=list.map(m=>{
    const st=statusOf(m);

    return `<tr>
      <td>
        <div class="medicine-cell">
          <span class="medicine-thumb">✚</span>
          <div>
            <strong>${escapeHTML(m.name)}</strong>
            <small>${escapeHTML(m.supplier||"No supplier")}</small>
          </div>
        </div>
      </td>
      <td>${escapeHTML(m.id)}</td>
      <td>${escapeHTML(m.category)}</td>
      <td>${m.qty} units</td>
      <td>${money(m.price)}</td>
      <td>${dateLabel(m.expiry)}</td>
      <td><span class="status ${statusClass(st)}">${st}</span></td>
      ${withActions?`<td>
        <button class="action-link" data-edit="${escapeHTML(m.id)}">Edit</button>
        <button class="action-link" data-delete="${escapeHTML(m.id)}">Delete</button>
      </td>`:""}
    </tr>`;
  }).join("");
}

function escapeHTML(value){
  return String(value).replace(/[&<>"']/g,c=>({
    "&":"&amp;",
    "<":"&lt;",
    ">":"&gt;",
    '"':"&quot;",
    "'":"&#39;"
  }[c]));
}

function renderDashboard(){
  $("totalMedicines").textContent=medicines.length;

  $("lowStockCount").textContent=
    medicines.filter(m=>m.qty>0&&m.qty<=m.minimum).length;

  $("expiringCount").textContent=
    medicines.filter(m=>daysUntil(m.expiry)>=0&&daysUntil(m.expiry)<=90)
    .length.toString().padStart(2,"0");

  $("recentMedicineRows").innerHTML=medicines.slice(-5).reverse().map(m=>`
    <tr>
      <td>
        <div class="medicine-cell">
          <span class="medicine-thumb">✚</span>
          <div>
            <strong>${escapeHTML(m.name)}</strong>
            <small>${escapeHTML(m.id)}</small>
          </div>
        </div>
      </td>
      <td>${escapeHTML(m.category)}</td>
      <td>${m.qty} units</td>
      <td>${money(m.price)}</td>
      <td>${dateLabel(m.expiry)}</td>
      <td><span class="status ${statusClass(statusOf(m))}">${statusOf(m)}</span></td>
    </tr>
  `).join("");
}

function renderStock(){
  $("stockUnits").textContent=
    medicines.reduce((s,m)=>s+m.qty,0).toLocaleString();

  $("stockLow").textContent=
    medicines.filter(m=>m.qty>0&&m.qty<=m.minimum).length;

  $("stockOut").textContent=
    medicines.filter(m=>m.qty===0).length;

  $("stockRows").innerHTML=medicines.map(m=>{
    let pct=Math.min(100,m.minimum?m.qty/(m.minimum*4)*100:100);

    return `<tr>
      <td>
        <div class="medicine-cell">
          <span class="medicine-thumb">✚</span>
          <div>
            <strong>${escapeHTML(m.name)}</strong>
            <small>${escapeHTML(m.id)}</small>
          </div>
        </div>
      </td>
      <td>${m.qty}</td>
      <td>${m.minimum}</td>
      <td>
        <div class="bar-track" style="width:110px">
          <i style="width:${pct}%;background:${m.qty===0?"#dd666b":m.qty<=m.minimum?"#e8a03c":"#28aa82"}"></i>
        </div>
      </td>
      <td><span class="status ${statusClass(statusOf(m))}">${statusOf(m)}</span></td>
      <td><button class="action-link" data-restock="${escapeHTML(m.id)}">＋ Restock</button></td>
    </tr>`;
  }).join("");
}

function renderSuppliers(){
  $("supplierRows").innerHTML=suppliers.map(s=>`
    <tr>
      <td>
        <div class="medicine-cell">
          <span class="medicine-thumb">♧</span>
          <strong>${escapeHTML(s.name)}</strong>
        </div>
      </td>
      <td>${escapeHTML(s.id)}</td>
      <td>${escapeHTML(s.phone)}</td>
      <td>${escapeHTML(s.email||"—")}</td>
      <td><span class="status in">Active</span></td>
    </tr>
  `).join("");
}

function renderExpiry(){
  const sorted=[...medicines].sort((a,b)=>a.expiry.localeCompare(b.expiry));

  const expired=sorted.filter(m=>daysUntil(m.expiry)<0).length;

  const within30=sorted.filter(m=>
    daysUntil(m.expiry)>=0&&daysUntil(m.expiry)<=30
  ).length;

  const within90=sorted.filter(m=>
    daysUntil(m.expiry)>=0&&daysUntil(m.expiry)<=90
  ).length;

  $("expiredCount").textContent=expired;
  $("expiry30").textContent=within30;
  $("expiry90").textContent=within90;

  $("expiryRows").innerHTML=sorted.map(m=>{
    const days=daysUntil(m.expiry);

    const label=days<0?"Expired":
      days===0?"Expires today":`${days} days`;

    const cls=days<0?"out":
      days<=30?"low":days<=90?"expiring":"in";

    return `<tr>
      <td><strong>${escapeHTML(m.name)}</strong></td>
      <td>${escapeHTML(m.id)}</td>
      <td>${m.qty}</td>
      <td>${dateLabel(m.expiry)}</td>
      <td>${label}</td>
      <td>
        <span class="status ${cls}">
          ${days<0?"Expired":days<=90?"Expiring Soon":"Valid"}
        </span>
      </td>
    </tr>`;
  }).join("");
}

function renderReports(){
  $("reportMedicines").textContent=medicines.length;

  $("reportUnits").textContent=
    medicines.reduce((s,m)=>s+m.qty,0).toLocaleString();

  $("reportSuppliers").textContent=suppliers.length;
}

function refreshAll(){
  renderDashboard();
  renderMedicineRows();
  renderStock();
  renderSuppliers();
  renderExpiry();
  renderReports();
  populateSaleMedicines();

  $("medicineRecordCount").textContent=medicines.length+" records";
}

function populateSaleMedicines(){
  const available=medicines.filter(m=>m.qty>0);

  $("saleMedicine").innerHTML=available.map(m=>
    `<option value="${escapeHTML(m.id)}">${escapeHTML(m.name)} — ${money(m.price)}</option>`
  ).join("");

  updateSaleTotal();
}

function openModal(id){
  $(id).classList.add("open");
}

function closeModal(id){
  $(id).classList.remove("open");
}

function openAddMedicine(){
  $("medicineForm").reset();
  $("editMedicineId").value="";
  $("medicineModalTitle").textContent="Add New Medicine";
  $("medicineId").disabled=false;
  $("medicineMinimum").value=10;

  openModal("medicineModal");
}

function editMedicine(id){
  const m=medicines.find(x=>x.id===id);

  if(!m)return;

  $("medicineModalTitle").textContent="Edit Medicine";
  $("editMedicineId").value=m.id;

  $("medicineName").value=m.name;
  $("medicineId").value=m.id;
  $("medicineId").disabled=true;

  $("medicineCategory").value=m.category;
  $("medicineQuantity").value=m.qty;
  $("medicinePrice").value=m.price;
  $("medicineMinimum").value=m.minimum;
  $("medicineExpiry").value=m.expiry;
  $("medicineSupplier").value=m.supplier||"";

  openModal("medicineModal");
}

function showPage(page){
  document.querySelectorAll(".page-view").forEach(el=>
    el.classList.remove("active")
  );

  $(page+"Page").classList.add("active");

  document.querySelectorAll(".nav-item").forEach(el=>
    el.classList.toggle("active",el.dataset.page===page)
  );

  const title=page==="dashboard"?"Dashboard":
    page==="sales"?"Sales & Billing":
    page==="expiry"?"Expiry Tracking":
    page.charAt(0).toUpperCase()+page.slice(1);

  $("breadcrumbTitle").textContent=title;

  const copy={
    dashboard:["OVERVIEW","Good morning, Admin ✦","Here’s what’s happening in your pharmacy today."],
    medicines:["INVENTORY","Medicine Management","Add, update and review your medicine records."],
    stock:["INVENTORY CONTROL","Stock Management","Keep track of stock levels and replenishment."],
    sales:["TRANSACTIONS","Sales & Billing","Create customer sales and manage billing."],
    suppliers:["PARTNERS","Supplier Management","Keep your supplier information organized."],
    expiry:["INVENTORY SAFETY","Expiry Tracking","Identify expired and soon-to-expire medicines."],
    reports:["ANALYTICS","Reports & Insights","Review your pharmacy inventory performance."]
  };

  $("pageEyebrow").textContent=copy[page][0];
  $("pageTitle").textContent=copy[page][1];
  $("pageSubtitle").textContent=copy[page][2];

  $("quickAddBtn").style.display=
    page==="dashboard"||page==="medicines"?"inline-block":"none";

  if(window.innerWidth<=800){
    $("sidebar").classList.remove("open");
  }
}

document.querySelectorAll(".nav-item").forEach(btn=>
  btn.addEventListener("click",()=>showPage(btn.dataset.page))
);

document.querySelectorAll("[data-go]").forEach(btn=>
  btn.addEventListener("click",()=>showPage(btn.dataset.go))
);

$("quickAddBtn").addEventListener("click",openAddMedicine);
$("addMedicineBtn").addEventListener("click",openAddMedicine);

$("addSupplierBtn").addEventListener("click",()=>{
  $("supplierForm").reset();
  openModal("supplierModal");
});

document.querySelectorAll("[data-close]").forEach(btn=>
  btn.addEventListener("click",()=>closeModal(btn.dataset.close))
);

document.querySelectorAll(".modal-backdrop").forEach(back=>
  back.addEventListener("click",e=>{
    if(e.target===back)back.classList.remove("open");
  })
);

// ADD AND UPDATE MEDICINE THROUGH C++ BACKEND
$("medicineForm").addEventListener("submit",async e=>{
  e.preventDefault();

  const editId=$("editMedicineId").value;

  const item={
    id:$("medicineId").value.trim(),
    name:$("medicineName").value.trim(),
    category:$("medicineCategory").value,
    qty:Number($("medicineQuantity").value),
    price:Number($("medicinePrice").value),
    minimum:Number($("medicineMinimum").value),
    expiry:$("medicineExpiry").value,
    supplier:$("medicineSupplier").value.trim()
  };

  try{
    if(editId){
      await apiRequest(
        "/medicines/"+encodeURIComponent(editId),
        "PUT",
        item
      );

      notify("Medicine updated successfully.");

    }else{
      await apiRequest("/medicines","POST",item);

      notify("New medicine added successfully.");
    }

    closeModal("medicineModal");
    $("medicineId").disabled=false;

    await loadMedicines();

  }catch(error){
    notify(error.message);
    console.error(error);
  }
});

// SUPPLIER FORM (CURRENTLY FRONTEND ONLY)
$("supplierForm").addEventListener("submit",e=>{
  e.preventDefault();

  const id=$("supplierId").value.trim();

  if(suppliers.some(s=>s.id===id)){
    notify("Supplier ID already exists.");
    return;
  }

  suppliers.push({
    id,
    name:$("supplierName").value.trim(),
    phone:$("supplierPhone").value.trim(),
    email:$("supplierEmail").value.trim()
  });

  closeModal("supplierModal");
  renderSuppliers();
  renderReports();

  notify("Supplier added successfully.");
});

// EDIT AND DELETE MEDICINES
$("medicineRows").addEventListener("click",async e=>{
  const edit=e.target.closest("[data-edit]");
  const del=e.target.closest("[data-delete]");

  if(edit){
    editMedicine(edit.dataset.edit);
  }

  if(del){
    const id=del.dataset.delete;

    if(confirm("Delete this medicine record?")){
      try{
        await apiRequest(
          "/medicines/"+encodeURIComponent(id),
          "DELETE"
        );

        await loadMedicines();
        notify("Medicine deleted successfully.");

      }catch(error){
        notify(error.message);
        console.error(error);
      }
    }
  }
});

// RESTOCK MEDICINES THROUGH BACKEND
$("stockRows").addEventListener("click",async e=>{
  const btn=e.target.closest("[data-restock]");

  if(!btn)return;

  const m=medicines.find(x=>x.id===btn.dataset.restock);

  if(!m)return;

  const amount=prompt("Enter quantity to add:","20");

  if(amount===null)return;

  const n=Number(amount);

  if(!Number.isInteger(n)||n<=0){
    notify("Enter a valid positive whole number.");
    return;
  }

  const updatedMedicine={
    ...m,
    qty:m.qty+n
  };

  try{
    await apiRequest(
      "/medicines/"+encodeURIComponent(m.id),
      "PUT",
      updatedMedicine
    );

    await loadMedicines();
    notify("Stock updated successfully.");

  }catch(error){
    notify(error.message);
    console.error(error);
  }
});

// MEDICINE SEARCH
$("medicineSearch").addEventListener("input",filterMedicines);
$("categoryFilter").addEventListener("change",filterMedicines);

function filterMedicines(){
  const q=$("medicineSearch").value.toLowerCase();
  const cat=$("categoryFilter").value;

  renderMedicineRows(
    medicines.filter(m=>
      (m.name.toLowerCase().includes(q)||
       m.id.toLowerCase().includes(q))&&
      (!cat||m.category===cat)
    )
  );
}

// SUPPLIER SEARCH
$("supplierSearch").addEventListener("input",()=>{
  const q=$("supplierSearch").value.toLowerCase();

  $("supplierRows").innerHTML=suppliers
    .filter(s=>
      s.name.toLowerCase().includes(q)||
      s.id.toLowerCase().includes(q)
    )
    .map(s=>`
      <tr>
        <td><strong>${escapeHTML(s.name)}</strong></td>
        <td>${escapeHTML(s.id)}</td>
        <td>${escapeHTML(s.phone)}</td>
        <td>${escapeHTML(s.email||"—")}</td>
        <td><span class="status in">Active</span></td>
      </tr>
    `).join("");
});

// SALES
$("saleMedicine").addEventListener("change",updateSaleTotal);
$("saleQuantity").addEventListener("input",updateSaleTotal);

function updateSaleTotal(){
  const m=medicines.find(x=>x.id===$("saleMedicine").value);

  $("saleTotal").textContent=money(
    m?m.price*Math.max(0,Number($("saleQuantity").value)||0):0
  );
}

// COMPLETE SALE AND UPDATE STOCK THROUGH BACKEND
$("completeSaleBtn").addEventListener("click",async()=>{
  const m=medicines.find(x=>x.id===$("saleMedicine").value);
  const qty=Number($("saleQuantity").value);

  if(!m||!Number.isInteger(qty)||qty<1){
    notify("Select a medicine and valid quantity.");
    return;
  }

  if(qty>m.qty){
    notify("Not enough stock available.");
    return;
  }

  try{
    await apiRequest(
      "/medicines/"+encodeURIComponent(m.id),
      "PUT",
      {
        ...m,
        qty:m.qty-qty
      }
    );

    await loadMedicines();
    notify("Sale completed and stock updated.");

  }catch(error){
    notify(error.message);
    console.error(error);
  }
});

// OTHER BUTTONS
$("printReportBtn").addEventListener("click",()=>window.print());

$("notificationBtn").addEventListener("click",()=>
  notify("You are viewing the frontend alerts.")
);

$("mobileMenu").addEventListener("click",()=>
  $("sidebar").classList.toggle("open")
);

$("currentDate").textContent=new Date().toLocaleDateString(
  "en-US",
  {
    weekday:"short",
    day:"numeric",
    month:"short",
    year:"numeric"
  }
);

// START APPLICATION
loadMedicines();
