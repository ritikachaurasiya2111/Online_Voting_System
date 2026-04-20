// ================= APP STATE =================
// Simulated Backend Database right in the browser!
let votersDB = [];
let votesDB = {
    'BJP': 0,
    'Congress': 0,
    'AAP': 0
};
let currentUser = null;

const ADMIN_PASSWORD = "admin123";

// ================= NAVIGATION =================
function navigate(sectionId) {
    // Hide all sections
    const sections = document.querySelectorAll('.view-section');
    sections.forEach(sec => {
        sec.classList.remove('active');
    });
    
    // Show target section
    const target = document.getElementById(sectionId);
    if(target) {
        target.classList.add('active');
    }

    // Reset Forms when navigating
    document.getElementById('registerForm').reset();
    document.getElementById('loginForm').reset();
    document.getElementById('loginError').classList.add('hidden');
    document.getElementById('adminError').classList.add('hidden');
}

// ================= AUTHENTICATION =================
function handleRegister(e) {
    e.preventDefault();
    const name = document.getElementById('regName').value.trim();
    const id = document.getElementById('regId').value.trim();
    const pass = document.getElementById('regPass').value.trim();

    // Check if voter ID exists
    const exists = votersDB.find(v => v.id === id);
    if(exists) {
        alert('Voter ID already registered! Please Login.');
        return;
    }

    // Register Voter
    votersDB.push({
        name: name,
        id: id,
        password: pass,
        hasVoted: false
    });

    alert('Registration Successful! Please login to vote.');
    navigate('login');
}

function handleLogin(e) {
    e.preventDefault();
    const id = document.getElementById('loginId').value.trim();
    const pass = document.getElementById('loginPass').value.trim();

    const voter = votersDB.find(v => v.id === id && v.password === pass);

    if(!voter) {
        document.getElementById('loginError').classList.remove('hidden');
        return;
    }

    if(voter.hasVoted) {
        alert('You have already cast your vote! Multiple voting is prohibited.');
        return;
    }

    // Login Success
    currentUser = voter;
    document.getElementById('voterNameDisplay').textContent = voter.name;
    navigate('dashboard');
}

function logout() {
    currentUser = null;
    navigate('home');
}

// ================= VOTING LOGIC =================
function castVote(party) {
    if(!currentUser) return; // Failsafe

    if(currentUser.hasVoted) {
        alert('Action Failed: You have already voted.');
        return;
    }

    // Update state
    votesDB[party]++;
    currentUser.hasVoted = true;

    // Show success
    navigate('success');
}

// ================= ADMIN ROUTINES =================
function handleAdminLogin(e) {
    e.preventDefault();
    const pass = document.getElementById('adminPass').value;

    if(pass !== ADMIN_PASSWORD) {
        document.getElementById('adminError').classList.remove('hidden');
        return;
    }

    // Success - Initialize Results UI
    document.getElementById('adminLoginView').classList.add('hidden');
    document.getElementById('adminResultsView').classList.remove('hidden');
    
    updateAdminResults();
}

function updateAdminResults() {
    let totalVotes = votesDB['BJP'] + votesDB['Congress'] + votesDB['AAP'];
    if(totalVotes === 0) totalVotes = 1; // Prevent division by zero for CSS

    let maxVotes = -1;
    let leader = "None";
    let isTie = false;

    for(const party in votesDB) {
        const count = votesDB[party];
        
        // Find leader
        if (count > maxVotes && count > 0) {
            maxVotes = count;
            leader = party;
            isTie = false;
        } else if (count === maxVotes && count > 0) {
            isTie = true;
        }

        // Update DOM visuals
        document.getElementById(`count${party}`).textContent = count;
        
        // Calculate percentage for progress bar width
        const percentage = (count / totalVotes) * 100;
        // Small timeout to allow transition to trigger
        setTimeout(() => {
            document.getElementById(`bar${party}`).style.width = `${percentage}%`;
        }, 100);
    }

    // Update Winner Text
    const winnerDisplay = document.getElementById('leaderName');
    if(maxVotes === -1) {
        winnerDisplay.textContent = "No votes cast yet.";
    } else if (isTie) {
        winnerDisplay.textContent = "TIE (Evaluating...)";
    } else {
        winnerDisplay.textContent = `${leader} (${maxVotes} votes)`;
    }
}

function resetAdmin() {
    document.getElementById('adminLoginView').classList.remove('hidden');
    document.getElementById('adminResultsView').classList.add('hidden');
    document.getElementById('adminPass').value = '';
}
